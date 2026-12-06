#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_RCP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_RCP_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Rcp.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_intrin_type V>
raze_nodiscard raze_always_inline V rcp_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = sve_f32(x);
        if constexpr (Raw) {
            const auto e = svrecpe_f32(a);
            return sve_ret<V>(svmul_f32_x(svptrue_b32(), e, svrecps_f32(a, e)));
        }
        else {
            return sve_ret<V>(svdivr_n_f32_x(svptrue_b32(), a, 1.0f));
        }
    }
    else {
        const auto a = sve_f64(x);
        if constexpr (Raw) {
            const auto e = svrecpe_f64(a);
            return sve_ret<V>(svmul_f64_x(svptrue_b64(), e, svrecps_f64(a, e)));
        }
        else {
            return sve_ret<V>(svdivr_n_f64_x(svptrue_b64(), a, 1.0));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(rcp_<ISA, T, Raw>(armsve_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armsve_tag, V x, M mask, V src) noexcept {
    return sve_select_raw<T>(rcp_<ISA, T, Raw>(armsve_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_RCP_H_
