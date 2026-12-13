#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDFIRSTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDFIRSTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FindFirstSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(armsve_tag, M x) noexcept {
    const auto pg = sve_mask_type<M> ? sve_whilelt<T>(0u, N) : sve_vla_ptrue<T>();
    return sve_pred_first_true<T>(pg, sve_to_pred<T>(x));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_any_mask_type M, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(armsve_tag, M x, ControlMask mask) noexcept {
    const auto pg = sve_mask_type<M> ? sve_whilelt<T>(0u, N) : sve_vla_ptrue<T>();
    return sve_pred_first_true<T>(pg, svand_b_z(pg, sve_to_pred<T>(x), sve_to_pred<T>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
