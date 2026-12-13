#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISZERO_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsZero.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_zero_(armsve_tag, V x) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmpeq_n_f32(sve_ptrue_for<V, u32>(), sve_f32(x), 0.0f);
    else if constexpr (std::is_same_v<T, f64>) p = svcmpeq_n_f64(sve_ptrue_for<V, u64>(), sve_f64(x), 0.0);
    else if constexpr (sizeof(T) == 1) p = svcmpeq_n_u8(sve_ptrue_for<V, u8>(), sve_u8(x), 0u);
    else if constexpr (sizeof(T) == 2) p = svcmpeq_n_u16(sve_ptrue_for<V, u16>(), sve_u16(x), 0u);
    else if constexpr (sizeof(T) == 4) p = svcmpeq_n_u32(sve_ptrue_for<V, u32>(), sve_u32(x), 0u);
    else p = svcmpeq_n_u64(sve_ptrue_for<V, u64>(), sve_u64(x), 0ull);
    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_zero_(armsve_tag, V x, M mask) noexcept {
    return sve_mask_and<T>(is_zero_<ISA, T>(armsve_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
