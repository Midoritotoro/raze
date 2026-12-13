#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPACT_COMPRESSSTORE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compact/CompressStore.h>
#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Unsafe, sve_any_vec_type V, sve_any_mask_type M, class Policy = unaligned_policy>
raze_always_inline void* compress_store_(armsve_tag, void* dst, V x, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto pg = sve_ptrue_for<V, u32>();
        const auto keep = svnot_b_z(pg, sve_to_pred<T>(mask));

        const auto packed = svcompact_u32(keep, sve_u32(x));
        const auto count = svcntp_b32(pg, keep);

        svbool_t st_b8;

        if constexpr (Unsafe) st_b8 = sve_ptrue_for<V, u8>();
        else st_b8 = svwhilelt_b8_u64(0ull, count * sizeof(T));

        svst1_u8(st_b8, static_cast<uint8_t*>(dst), svreinterpret_u8_u32(packed));
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
    else if constexpr (sizeof(T) == 8) {
        const auto pg = sve_ptrue_for<V, u64>();
        const auto keep = svnot_b_z(pg, sve_to_pred<T>(mask));

        const auto packed = svcompact_u64(keep, sve_u64(x));
        const u64 count = svcntp_b64(pg, keep);

        svbool_t st_b8;

        if constexpr (Unsafe) st_b8 = sve_ptrue_for<V, u8>();
        else st_b8 = svwhilelt_b8_u64(0ull, count * sizeof(T));

        svst1_u8(st_b8, static_cast<uint8_t*>(dst), svreinterpret_u8_u64(packed));
        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(count * sizeof(T)));
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN && !sve_sizeless_type<V>) return compress_store_<ISA, T, Unsafe>(armneon_tag{}, dst, x, mask);
    else if constexpr (sizeof(T) == 2) {
        const auto pg16 = sve_ptrue_for<V, u16>();
        const auto pg32 = sve_ptrue_for<V, u32>();
        const auto keep16 = svnot_b_z(pg16, sve_to_pred<T>(mask));

        const auto keep_lo = svunpklo_b(keep16);
        const auto keep_hi = svunpkhi_b(keep16);

        const auto p_lo = svcompact_u32(keep_lo, svunpklo_u32(sve_u16(x)));
        const auto p_hi = svcompact_u32(keep_hi, svunpkhi_u32(sve_u16(x)));

        const auto c_lo = svcntp_b32(pg32, keep_lo);
        const auto c_hi = svcntp_b32(pg32, keep_hi);

        const auto n_lo = svuzp1_u16(svreinterpret_u16_u32(p_lo), svreinterpret_u16_u32(p_lo));
        const auto n_hi = svuzp1_u16(svreinterpret_u16_u32(p_hi), svreinterpret_u16_u32(p_hi));

        uint8_t* p8 = static_cast<uint8_t*>(dst);
        svst1_u8(svwhilelt_b8_u64(0ull, c_lo * 2), p8, svreinterpret_u8_u16(n_lo));
        svst1_u8(svwhilelt_b8_u64(0ull, c_hi * 2), p8 + c_lo * 2, svreinterpret_u8_u16(n_hi));

        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>((c_lo + c_hi) * sizeof(T)));
    }
    else {
        const auto pg8  = sve_ptrue_for<V, u8>();
        const auto pg32 = sve_ptrue_for<V, u32>();
        const auto keep8 = svnot_b_z(pg8, sve_to_pred<T>(mask));

        const auto keep16_lo = svunpklo_b(keep8);
        const auto keep16_hi = svunpkhi_b(keep8);

        const auto x16_lo = svunpklo_u16(sve_u8(x));
        const auto x16_hi = svunpkhi_u16(sve_u8(x));

        auto store_quarter = [&](auto k32, auto vals, uint8_t* ptr) raze_always_inline_lambda -> u64 {
            const auto packed = svcompact_u32(k32, vals);
            const auto cnt = svcntp_b32(pg32, k32);

            svst1b_u32(svwhilelt_b32_u64(0ull, cnt), ptr, packed);
            return cnt;
        };

        uint8_t* p8 = static_cast<uint8_t*>(dst);

        const u64 c0 = store_quarter(svunpklo_b(keep16_lo), svunpklo_u32(x16_lo), p8);
        const u64 c1 = store_quarter(svunpkhi_b(keep16_lo), svunpkhi_u32(x16_lo), p8 + c0);
        const u64 c2 = store_quarter(svunpklo_b(keep16_hi), svunpklo_u32(x16_hi), p8 + c0 + c1);
        const u64 c3 = store_quarter(svunpkhi_b(keep16_hi), svunpkhi_u32(x16_hi), p8 + c0 + c1 + c2);

        return algorithm::bytes_pointer_offset(dst, static_cast<sizetype>(c0 + c1 + c2 + c3));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
