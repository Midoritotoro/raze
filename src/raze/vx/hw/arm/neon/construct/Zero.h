#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ZERO_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V zero_(armneon_tag) noexcept {
    return as<V>(vdupq_n_u64(0));
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V zero_(armneon_tag, M) noexcept {
    return zero_<ISA, V, T>(armneon_tag{});
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V zero_(armneon_tag, M mask, V src) noexcept {
    return neon_select_raw(zero_<ISA, V, T>(armneon_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ZERO_H_
