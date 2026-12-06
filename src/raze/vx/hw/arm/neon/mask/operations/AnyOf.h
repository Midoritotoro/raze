#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(armneon_tag, M x) noexcept {
    return vmaxvq_u32(neon_u32(x)) != 0;
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(armneon_tag, M x, ControlMask mask) noexcept {
    return any_of_<ISA, T>(armneon_tag{}, mask_and_<ISA, T>(armneon_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ANYOF_H_
