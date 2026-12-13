#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISFINITE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISFINITE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsFinite.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_finite_(armsve_tag, V x) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmplt_n_u32(sve_ptrue_for<V, u32>(), svlsl_n_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), 1), 0xFF000000u);
    else p = svcmplt_n_u64(sve_ptrue_for<V, u64>(), svlsl_n_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), 1), 0xFFE0000000000000ull);
    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_finite_(armsve_tag, V x, M mask) noexcept {
    return sve_mask_and<T>(is_finite_<ISA, T>(armsve_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
