#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/AnyOf.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(armsve_tag, M x) noexcept {
    const svbool_t pg = sve_ptrue<T>();
    return svptest_any(pg, sve_to_pred<T>(x));
}

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M, sve_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(armsve_tag, M x, ControlMask mask) noexcept {
    const svbool_t pg = sve_ptrue<T>();
    return svptest_any(pg, svand_b_z(pg, sve_to_pred<T>(x), sve_to_pred<T>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ANYOF_H_
