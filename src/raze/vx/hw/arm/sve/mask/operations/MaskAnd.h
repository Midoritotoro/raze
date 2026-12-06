#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKAND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKAND_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline M mask_and_(armsve_tag, M x, M y) noexcept {
    return sve_ret<M>(svand_u8_x(svptrue_b8(), sve_u8(x), sve_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M, sve_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(armsve_tag, M x, M y, ControlMask mask) noexcept {
    return sve_ret<M>(svand_u8_x(svptrue_b8(), svand_u8_x(svptrue_b8(), sve_u8(x), sve_u8(y)), sve_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, sve_mask_type M, sve_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(armsve_tag, M x, M y, ControlMask mask, M src) noexcept {
    return sve_select_raw<T>(mask_and_<ISA, T>(armsve_tag{}, x, y), src, as<M>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKAND_H_
