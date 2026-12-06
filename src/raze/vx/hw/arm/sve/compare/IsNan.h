#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISNAN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISNAN_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsNan.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_nan_(armsve_tag, V x) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmpne_f32(svptrue_b32(), sve_f32(x), sve_f32(x));
    else                                  p = svcmpne_f64(svptrue_b64(), sve_f64(x), sve_f64(x));
    return sve_from_pred<sve_mask_vec_t<T>, T>(p);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_nan_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(is_nan_<ISA, T>(armsve_tag{}, x), as<sve_mask_vec_t<T>>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISNAN_H_
