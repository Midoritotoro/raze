#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, neon_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(armneon_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        const uint8x16_t bits = vandq_u8(neon_u8(mask), vdupq_n_u8(1u));
        if constexpr (N == 16) {
            vst1q_u8(reinterpret_cast<u8*>(mem), bits);
        }
        else {
            alignas(16) u8 buf[16];
            vst1q_u8(buf, bits);
            std::memcpy(mem, buf, N);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const uint8x8_t bits = vmovn_u16(vandq_u16(neon_u16(mask), vdupq_n_u16(1u)));
        if constexpr (N == 8) {
            vst1_u8(reinterpret_cast<u8*>(mem), bits);
        }
        else {
            alignas(8) u8 buf[8];
            vst1_u8(buf, bits);
            std::memcpy(mem, buf, N);
        }
    }
    else if constexpr (sizeof(T) == 4) {
        const uint16x4_t b16 = vmovn_u32(vandq_u32(neon_u32(mask), vdupq_n_u32(1u)));
        const uint8x8_t b8 = vmovn_u16(vcombine_u16(b16, b16));
        const u32 packed = vget_lane_u32(vreinterpret_u32_u8(b8), 0);
        std::memcpy(mem, &packed, N < 4 ? N : 4);
    }
    else {
        if constexpr (N >= 1) mem[0] = (vgetq_lane_u64(neon_u64(mask), 0) != 0);
        if constexpr (N >= 2) mem[1] = (vgetq_lane_u64(neon_u64(mask), 1) != 0);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_STOREMASK_H_
