#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_RSQRT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_RSQRT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rsqrt.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_any_vec_type V>
raze_nodiscard raze_always_inline V rsqrt_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = sve_f32(x);
        if constexpr (Raw) {
            const auto e = svrsqrte_f32(a);
            const auto pg = sve_ptrue_for<V, u32>();
            return sve_ret<V>(svmul_f32_x(pg, e, svrsqrts_f32(svmul_f32_x(pg, a, e), e)));
        }
        else return sve_ret<V>(svdivr_n_f32_x(sve_ptrue_for<V, u32>(), svsqrt_f32_x(sve_ptrue_for<V, u32>(), a), 1.0f));
    }
    else {
        const auto a = sve_f64(x);
        if constexpr (Raw) {
            const auto e = svrsqrte_f64(a);
            const auto pg = sve_ptrue_for<V, u64>();
            return sve_ret<V>(svmul_f64_x(pg, e, svrsqrts_f64(svmul_f64_x(pg, a, e), e)));
        }
        else return sve_ret<V>(svdivr_n_f64_x(sve_ptrue_for<V, u64>(), svsqrt_f64_x(sve_ptrue_for<V, u64>(), a), 1.0));
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw<T>(rsqrt_<ISA, T, Raw>(armsve_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(armsve_tag, V x, M mask, V src) noexcept {
    return sve_select_raw<T>(rsqrt_<ISA, T, Raw>(armsve_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
