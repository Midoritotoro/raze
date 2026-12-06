#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ALLBITS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ALLBITS_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V all_bits_(armneon_tag) noexcept {
    return as<V>(vdupq_n_u8(0xFFu));
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(armneon_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(armneon_tag, M mask, V src) noexcept {
    return neon_select_raw(all_bits_<ISA, V, T>(armneon_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_CONSTRUCT_ALLBITS_H_
