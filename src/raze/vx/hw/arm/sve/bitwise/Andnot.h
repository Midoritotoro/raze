#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/bitwise/Andnot.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(armsve_tag, V x, V y) noexcept {
    return sve_ret<V>(svbic_u8_x(svptrue_b8(), sve_u8(y), sve_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(bit_andnot_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(bit_andnot_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_ANDNOT_H_
