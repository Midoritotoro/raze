#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDLASTNOTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDLASTNOTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FindLastNotSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/FindLastSet.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_not_set_(armsve_tag, M x) noexcept {
    return find_last_set_<ISA, N, T, Unsafe>(armsve_tag{}, mask_not_<ISA, N, T>(armsve_tag{}, x));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_any_mask_type M, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_not_set_(armsve_tag, M x, ControlMask mask) noexcept {
    using R = std::conditional_t<vla_pred_type<M>, svbool_t, M>;
    const auto pg = sve_mask_type<M> ? sve_whilelt<T>(0u, N) : sve_vla_ptrue<T>();
    const auto unset = svbic_b_z(pg, sve_to_pred<T>(mask), sve_to_pred<T>(x));
    return find_last_set_<ISA, N, T, Unsafe>(armsve_tag{}, sve_from_pred<R, T>(unset));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
