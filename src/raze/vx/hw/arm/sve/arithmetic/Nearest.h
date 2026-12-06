#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_NEAREST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_NEAREST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Nearest.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline V nearest_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svrintn_f32_x(svptrue_b32(), sve_f32(x)));
    else                                  return sve_ret<V>(svrintn_f64_x(svptrue_b64(), sve_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V nearest_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(nearest_<ISA, T>(armsve_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V nearest_(armsve_tag, V x, M mask, V src) noexcept {
    return sve_select_raw<T>(nearest_<ISA, T>(armsve_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_NEAREST_H_
