#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPACT_COMPRESSSTORE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/wasm/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/wasm/memory/Load.h>
#include <src/raze/vx/hw/wasm/memory/Store.h>
#include <src/raze/vx/hw/x86/compact/CompressTables.h>
#include <cstring>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <bool Unsafe, class Policy>
raze_always_inline void wasm_store_compressed_bytes(void* dst, v128_t packed, u32 bytes) noexcept {
    if constexpr (Unsafe) {
        store_(wasm_tag{}, dst, packed, Policy{});
    }
    else {
        if (bytes == 16) {
            store_(wasm_tag{}, dst, packed, Policy{});
            return;
        }
        u8* p = static_cast<u8*>(dst);
        alignas(16) u8 buf[16];
        storea_(wasm_tag{}, buf, packed);
        u32 off = 0;
        if (bytes >= 8) { std::memcpy(p + off, buf + off, 8); off += 8; }
        if ((bytes - off) >= 4) { std::memcpy(p + off, buf + off, 4); off += 4; }
        if ((bytes - off) >= 2) { std::memcpy(p + off, buf + off, 2); off += 2; }
        if ((bytes - off) >= 1) { p[off] = buf[off]; }
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, wasm_intrin_type V, wasm_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(wasm_tag, void* dst, V x, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 8) {
        const u32 bits = static_cast<u32>(wasm_to_bitmask_impl<ISA, T>(mask)) & 3u;
        const v128_t tbl = loada_<ISA, v128_t>(wasm_tag{}, ::raze::vx::tables_sse<8>.shuffle[bits]);
        const v128_t packed = wasm_i8x16_swizzle(x, tbl);
        const u32 bytes = ::raze::vx::tables_sse<8>.size[bits];
        wasm_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 4) {
        const u32 bits = static_cast<u32>(wasm_to_bitmask_impl<ISA, T>(mask)) & 0xFu;
        const v128_t tbl = loada_<ISA, v128_t>(wasm_tag{}, ::raze::vx::tables_sse<4>.shuffle[bits]);
        const v128_t packed = wasm_i8x16_swizzle(x, tbl);
        const u32 bytes = ::raze::vx::tables_sse<4>.size[bits];
        wasm_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 2) {
        const u32 bits = static_cast<u32>(wasm_to_bitmask_impl<ISA, T>(mask)) & 0xFFu;
        const v128_t tbl = loada_<ISA, v128_t>(wasm_tag{}, ::raze::vx::tables_sse<2>.shuffle[bits]);
        const v128_t packed = wasm_i8x16_swizzle(x, tbl);
        const u32 bytes = ::raze::vx::tables_sse<2>.size[bits];
        wasm_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else {
        const u32 bits = static_cast<u32>(wasm_to_bitmask_impl<ISA, T>(mask)) & 0xFFFFu;
        const u32 lo_bits = bits & 0xFFu;
        const u32 hi_bits = (bits >> 8) & 0xFFu;

        u64 lo_u64 = 0, hi_u64 = 0;
        std::memcpy(&lo_u64, ::raze::vx::tables_sse<1>.shuffle[lo_bits], 8);
        std::memcpy(&hi_u64, ::raze::vx::tables_sse<1>.shuffle[hi_bits], 8);
        const v128_t lo_tbl = wasm_u64x2_make(lo_u64, 0x8080808080808080ull);
        const v128_t hi_tbl = wasm_i8x16_add(wasm_u64x2_make(hi_u64, 0x8080808080808080ull), wasm_i8x16_splat(8));

        const v128_t c_lo = wasm_i8x16_swizzle(x, lo_tbl);
        const v128_t c_hi = wasm_i8x16_swizzle(x, hi_tbl);

        const u32 lo_sz = ::raze::vx::tables_sse<1>.size[lo_bits];
        const u32 hi_sz = ::raze::vx::tables_sse<1>.size[hi_bits];

        const v128_t iota = wasm_iota_u8();
        const v128_t v_lo_sz = wasm_u8x16_splat(static_cast<u8>(lo_sz));
        const v128_t hi_mask = wasm_u8x16_ge(iota, v_lo_sz);
        const v128_t hi_idx = wasm_i8x16_sub(iota, v_lo_sz);
        const v128_t packed = wasm_v128_bitselect(wasm_i8x16_swizzle(c_hi, hi_idx), c_lo, hi_mask);

        const u32 bytes = lo_sz + hi_sz;
        wasm_store_compressed_bytes<Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
