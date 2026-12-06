#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FINDFIRSTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FINDFIRSTSET_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, neon_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(armneon_tag, M x) noexcept {
    return math::ctz_n_bits<ISA, N, Unsafe>(neon_to_bitmask_impl<T>(x));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(armneon_tag, M x, ControlMask mask) noexcept {
    return math::ctz_n_bits<ISA, N, Unsafe>(neon_to_bitmask_impl<T>(mask_and_<ISA, T>(armneon_tag{}, x, as<M>(mask))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FINDFIRSTSET_H_
