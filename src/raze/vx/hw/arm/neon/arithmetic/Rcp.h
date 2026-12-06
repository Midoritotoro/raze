#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_RCP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_RCP_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = neon_f32(x);
        if constexpr (Raw) {
            const auto e = vrecpeq_f32(a);
            return as<V>(vmulq_f32(e, vrecpsq_f32(a, e)));
        }
        else {
            return as<V>(vdivq_f32(vdupq_n_f32(1.0f), a));
        }
    }
    else {
        const auto a = neon_f64(x);
        if constexpr (Raw) {
            const auto e = vrecpeq_f64(a);
            return as<V>(vmulq_f64(e, vrecpsq_f64(a, e)));
        }
        else {
            return as<V>(vdivq_f64(vdupq_n_f64(1.0), a));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(rcp_<ISA, T, Raw>(armneon_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x, M mask, V src) noexcept {
    return neon_select_raw(rcp_<ISA, T, Raw>(armneon_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_RCP_H_
