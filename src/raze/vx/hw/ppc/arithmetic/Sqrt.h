#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_SQRT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_SQRT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <cmath>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V sqrt_(ppc_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (has_vsx<ISA>) {
            return as<V>(vec_sqrt(ppc_f32(x)));
        }
        else {
            const auto fx = ppc_f32(x);
            return as<V>(traits::ppc_f32_t{ std::sqrt(fx[0]), std::sqrt(fx[1]), std::sqrt(fx[2]), std::sqrt(fx[3]) });
        }
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<V>(vec_sqrt(ppc_f64(x)));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V sqrt_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(sqrt_<ISA, T>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V sqrt_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(sqrt_<ISA, T>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

