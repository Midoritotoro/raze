#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_FNMA_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_FNMA_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Fnma.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Mul.h>
#include <src/raze/vx/hw/arm/sve/arithmetic/Sub.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V fnma_(armsve_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svmls_f32_x(sve_ptrue_for<V, u32>(), sve_f32(z), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svmls_f64_x(sve_ptrue_for<V, u64>(), sve_f64(z), sve_f64(x), sve_f64(y)));
    else return sub_<ISA, T>(armsve_tag{}, z, mul_<ISA, T>(armsve_tag{}, x, y));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V fnma_(armsve_tag, V x, V y, V z, M mask) noexcept {
    return sve_selectz_raw<T>(fnma_<ISA, T>(armsve_tag{}, x, y, z), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V fnma_(armsve_tag, V x, V y, V z, M mask, V src) noexcept {
    return sve_select_raw<T>(fnma_<ISA, T>(armsve_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
