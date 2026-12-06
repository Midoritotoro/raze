#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_FNMS_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fnms_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmsq_f32(vnegq_f32(neon_f32(z)), neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vfmsq_f64(vnegq_f64(neon_f64(z)), neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V fnms_(armneon_tag, V x, V y, V z, M mask) noexcept {
    return neon_selectz_raw(fnms_<ISA, T>(armneon_tag{}, x, y, z), mask);
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V fnms_(armneon_tag, V x, V y, V z, M mask, V src) noexcept {
    return neon_select_raw(fnms_<ISA, T>(armneon_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_FNMS_H_
