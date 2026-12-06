#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPACT_COMPRESSSTORE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/arm/neon/memory/Store.h>
#include <src/raze/vx/hw/x86/compact/CompressTables.h>
#include <cstring>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <bool Unsafe, class Policy>
raze_always_inline void neon_store_compressed_bytes(void* dst, uint8x16_t packed, u32 bytes) noexcept {
    if constexpr (Unsafe) {
        if constexpr (!std::same_as<Policy, unaligned_policy>)
            vst1q_u8(std::assume_aligned<16>(static_cast<u8*>(dst)), packed);
        else
            vst1q_u8(static_cast<u8*>(dst), packed);
    }
    else {
        u8* p = static_cast<u8*>(dst);
        if (bytes == 16) {
            if constexpr (!std::same_as<Policy, unaligned_policy>)
                vst1q_u8(std::assume_aligned<16>(p), packed);
            else
                vst1q_u8(p, packed);
            return;
        }
        u64 tail = 0;
        u32 rem = bytes;
        if (rem >= 8) {
            vst1_u8(p, vget_low_u8(packed));
            p += 8;
            rem -= 8;
            tail = vgetq_lane_u64(vreinterpretq_u64_u8(packed), 1);
        }
        else {
            tail = vgetq_lane_u64(vreinterpretq_u64_u8(packed), 0);
        }
        if (rem >= 4) {
            const u32 v32 = static_cast<u32>(tail);
            std::memcpy(p, &v32, 4);
            p += 4;
            tail >>= 32;
            rem -= 4;
        }
        if (rem >= 2) {
            const u16 v16 = static_cast<u16>(tail);
            std::memcpy(p, &v16, 2);
            p += 2;
            tail >>= 16;
            rem -= 2;
        }
        if (rem >= 1)
            *p = static_cast<u8>(tail);
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, neon_intrin_type V, neon_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(armneon_tag, void* dst, V x, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 8) {
        const u32 bits = static_cast<u32>(neon_to_bitmask_impl<T>(mask)) & 3u;
        const uint8x16_t packed = vqtbl1q_u8(neon_u8(x), vld1q_u8(::raze::vx::tables_sse<8>.shuffle[bits]));
        const u32 bytes = ::raze::vx::tables_sse<8>.size[bits];
        neon_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 4) {
        const u32 bits = static_cast<u32>(neon_to_bitmask_impl<T>(mask)) & 0xFu;
        const uint8x16_t packed = vqtbl1q_u8(neon_u8(x), vld1q_u8(::raze::vx::tables_sse<4>.shuffle[bits]));
        const u32 bytes = ::raze::vx::tables_sse<4>.size[bits];
        neon_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 2) {
        const u32 bits = static_cast<u32>(neon_to_bitmask_impl<T>(mask)) & 0xFFu;
        const uint8x16_t packed = vqtbl1q_u8(neon_u8(x), vld1q_u8(::raze::vx::tables_sse<2>.shuffle[bits]));
        const u32 bytes = ::raze::vx::tables_sse<2>.size[bits];
        neon_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else {
        const u32 bits = static_cast<u32>(neon_to_bitmask_impl<T>(mask)) & 0xFFFFu;
        const u32 lo_bits = bits & 0xFFu;
        const u32 hi_bits = (bits >> 8) & 0xFFu;

        const uint8x8_t lo_tbl = vld1_u8(::raze::vx::tables_sse<1>.shuffle[lo_bits]);
        const uint8x8_t hi_tbl = vld1_u8(::raze::vx::tables_sse<1>.shuffle[hi_bits]);

        const uint8x8_t c_lo = vtbl1_u8(vget_low_u8(neon_u8(x)), lo_tbl);
        const uint8x8_t c_hi = vtbl1_u8(vget_high_u8(neon_u8(x)), hi_tbl);

        const u32 lo_sz = ::raze::vx::tables_sse<1>.size[lo_bits];
        const u32 hi_sz = ::raze::vx::tables_sse<1>.size[hi_bits];

        const uint8x16_t comb = vcombine_u8(c_lo, c_hi);
        const uint8x16_t mask_hi = vcgeq_u8(neon_iota_u8(), vdupq_n_u8(static_cast<u8>(lo_sz)));
        const uint8x16_t idx = vaddq_u8(neon_iota_u8(), vandq_u8(mask_hi, vdupq_n_u8(static_cast<u8>(8u - lo_sz))));
        const uint8x16_t packed = vqtbl1q_u8(comb, idx);

        const u32 bytes = lo_sz + hi_sz;
        neon_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
