#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/AllOf.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(armsve_tag, M x) noexcept {
    if constexpr (!sve_mask_type<M>) {
        const auto pg = sve_vla_ptrue<T>();
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
    else if constexpr (N == 0) return true;
    else if constexpr (N == sizeof(M) / sizeof(T)) {
        const auto pg = sve_ptrue<T>();
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
    else {
        const auto pg = sve_whilelt<T>(0u, static_cast<u32>(N));
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(armsve_tag, M x, ControlMask mask) noexcept {
    if constexpr (!sve_mask_type<M>) {
        const auto pg = sve_to_pred<T>(mask);
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
    else if constexpr (N == 0) return true;
    else if constexpr (N == sizeof(M) / sizeof(T)) {
        const auto pg = sve_to_pred<T>(mask);
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
    else {
        const auto pg_n = sve_whilelt<T>(0u, static_cast<u32>(N));
        const auto pg = svand_b_z(pg_n, pg_n, sve_to_pred<T>(mask));
        return !svptest_any(pg, svnot_b_z(pg, sve_to_pred<T>(x)));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
