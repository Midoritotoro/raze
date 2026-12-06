#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, sve_mask_type M>
    requires ((sizeof(M) / sizeof(T)) <= 64)
raze_nodiscard raze_always_inline auto sve_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = sizeof(M) / sizeof(T);
    using MaskType = mmask_for_elements_t<N>;

    if constexpr (sizeof(T) == 8) {
        const svbool_t pg = svptrue_b64();
        const svuint64_t bits = svlsl_u64_x(pg, svand_n_u64_x(pg, sve_u64(m), 1ull), svindex_u64(0, 1));
        return static_cast<MaskType>(svorv_u64(pg, bits));
    }
    else if constexpr (sizeof(T) == 4) {
        const svbool_t pg = svptrue_b32();
        const svuint32_t lane_idx = svand_n_u32_x(pg, svindex_u32(0, 1), 31u);
        const svuint32_t shifted = svlsl_u32_x(pg, svand_n_u32_x(pg, sve_u32(m), 1u), lane_idx);
        const svbool_t pg_lo = svwhilelt_b32_u32(0u, 32u);
        const u64 lo = svorv_u32(pg_lo, shifted);
        if constexpr (N <= 32) {
            return static_cast<MaskType>(lo);
        }
        else {
            const svbool_t pg_hi = svnot_b_z(pg, pg_lo);
            const u64 hi = svorv_u32(pg_hi, shifted);
            return static_cast<MaskType>((hi << 32) | lo);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const svbool_t pg = svptrue_b64();
        const svuint64_t t = svand_n_u64_x(pg, sve_u64(m), 0x0008000400020001ull);
        const svuint64_t h = svlsr_n_u64_x(pg, svmul_n_u64_x(pg, t, 0x0001000100010001ull), 48);
        const svuint64_t s = svlsl_u64_x(pg, h, svindex_u64(0, 4));
        return static_cast<MaskType>(svorv_u64(pg, s));
    }
    else {
        const svbool_t pg = svptrue_b64();
        const svuint64_t t = svand_n_u64_x(pg, sve_u64(m), 0x8040201008040201ull);
        const svuint64_t h = svlsr_n_u64_x(pg, svmul_n_u64_x(pg, t, 0x0101010101010101ull), 56);
        const svuint64_t s = svlsl_u64_x(pg, h, svindex_u64(0, 8));
        return static_cast<MaskType>(svorv_u64(pg, s));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M>
    requires ((sizeof(M) / sizeof(T)) <= 64)
raze_nodiscard raze_always_inline auto to_bitmask_(armsve_tag, M x) noexcept {
    return sve_to_bitmask_impl<T>(x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_TOBITMASK_H_
