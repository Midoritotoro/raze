#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(armneon_tag, V x, V y) noexcept {
    return as<V>(vbicq_u8(neon_u8(y), neon_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(bit_andnot_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(bit_andnot_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_ANDNOT_H_
