#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(armneon_tag) noexcept {
    return as<M>(vdupq_n_u8(0));
}

template <arch::ISA ISA, u32 N, neon_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(armneon_tag, bool v) noexcept {
    return as<M>(vdupq_n_u8(static_cast<u8>(-static_cast<i8>(v))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKBROADCAST_H_
