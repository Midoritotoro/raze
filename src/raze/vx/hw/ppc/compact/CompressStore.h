#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPACT_COMPRESSSTORE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/ppc/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/ppc/memory/Load.h>
#include <src/raze/vx/hw/ppc/memory/Store.h>
#include <src/raze/vx/hw/x86/compact/CompressTables.h>
#include <cstring>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, bool Unsafe, class Policy>
raze_always_inline void ppc_store_compressed_bytes(void* dst, traits::ppc_u8_t packed, u32 bytes) noexcept {
    if constexpr (Unsafe) {
        store_(ppc_tag{}, dst, packed, Policy{});
    }
    else {
        if (bytes == 16) {
            store_(ppc_tag{}, dst, packed, Policy{});
            return;
        }
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p9<ISA>) {
            ppc_stxvl(packed, dst, bytes);
            return;
        }
#endif
        u8* p = static_cast<u8*>(dst);
        alignas(16) u8 buf[16];
        storea_(ppc_tag{}, buf, packed);
        u32 off = 0;
        if (bytes >= 8) { std::memcpy(p + off, buf + off, 8); off += 8; }
        if ((bytes - off) >= 4) { std::memcpy(p + off, buf + off, 4); off += 4; }
        if ((bytes - off) >= 2) { std::memcpy(p + off, buf + off, 2); off += 2; }
        if ((bytes - off) >= 1) { p[off] = buf[off]; }
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, ppc_intrin_type V, ppc_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(ppc_tag, void* dst, V x, M mask, Policy = Policy{}) noexcept {
    const auto ux = ppc_u8(x);
    if constexpr (sizeof(T) == 8) {
        const u32 bits = static_cast<u32>(ppc_to_bitmask_impl<ISA, T>(mask)) & 3u;
        const auto tbl = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, ::raze::vx::tables_sse<8>.shuffle[bits]);
        const auto packed = vec_perm(ux, ux, tbl);
        const u32 bytes = ::raze::vx::tables_sse<8>.size[bits];
        ppc_store_compressed_bytes<ISA, Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 4) {
        const u32 bits = static_cast<u32>(ppc_to_bitmask_impl<ISA, T>(mask)) & 0xFu;
        const auto tbl = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, ::raze::vx::tables_sse<4>.shuffle[bits]);
        const auto packed = vec_perm(ux, ux, tbl);
        const u32 bytes = ::raze::vx::tables_sse<4>.size[bits];
        ppc_store_compressed_bytes<ISA, Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else if constexpr (sizeof(T) == 2) {
        const u32 bits = static_cast<u32>(ppc_to_bitmask_impl<ISA, T>(mask)) & 0xFFu;
        const auto tbl = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, ::raze::vx::tables_sse<2>.shuffle[bits]);
        const auto packed = vec_perm(ux, ux, tbl);
        const u32 bytes = ::raze::vx::tables_sse<2>.size[bits];
        ppc_store_compressed_bytes<ISA, Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
    else {
        const u32 bits = static_cast<u32>(ppc_to_bitmask_impl<ISA, T>(mask)) & 0xFFFFu;
        const u32 lo_bits = bits & 0xFFu;
        const u32 hi_bits = (bits >> 8) & 0xFFu;

        alignas(16) u8 lo_buf[16]{};
        alignas(16) u8 hi_buf[16]{};
        std::memcpy(lo_buf, ::raze::vx::tables_sse<1>.shuffle[lo_bits], 8);
        std::memcpy(hi_buf, ::raze::vx::tables_sse<1>.shuffle[hi_bits], 8);

        const auto lo_tbl = loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, lo_buf);
        const auto hi_tbl = vec_add(loada_<ISA, traits::ppc_u8_t>(ppc_tag{}, hi_buf), vec_splats(u8(8)));

        const auto c_lo = vec_perm(ux, ux, lo_tbl);
        const auto c_hi = vec_perm(ux, ux, hi_tbl);

        const u32 lo_sz = ::raze::vx::tables_sse<1>.size[lo_bits];
        const u32 hi_sz = ::raze::vx::tables_sse<1>.size[hi_bits];

        const auto iota = ppc_iota_u8();
        const auto mask_hi = (traits::ppc_u8_t)vec_cmpge(iota, vec_splats(static_cast<u8>(lo_sz)));
        const auto comb_idx = vec_add(iota, vec_and(mask_hi, vec_splats(static_cast<u8>(16u - lo_sz))));
        const auto packed = vec_perm(c_lo, c_hi, comb_idx);

        const u32 bytes = lo_sz + hi_sz;
        ppc_store_compressed_bytes<ISA, Unsafe, Policy>(dst, packed, bytes);
        return algorithm::bytes_pointer_offset(dst, bytes);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

