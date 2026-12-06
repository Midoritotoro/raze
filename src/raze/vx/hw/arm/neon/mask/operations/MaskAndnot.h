#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKANDNOT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y) noexcept {
    return as<M>(vbicq_u8(neon_u8(y), neon_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y, ControlMask mask) noexcept {
    return as<M>(vandq_u8(vbicq_u8(neon_u8(y), neon_u8(x)), neon_u8(mask)));
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_andnot_(armneon_tag, M x, M y, ControlMask mask, M src) noexcept {
    return as<M>(vbslq_u8(neon_u8(mask), vbicq_u8(neon_u8(y), neon_u8(x)), neon_u8(src)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKANDNOT_H_
