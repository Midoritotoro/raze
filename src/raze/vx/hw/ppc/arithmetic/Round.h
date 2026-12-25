#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_ROUND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_ROUND_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <raze/math/BitCast.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V round_(ppc_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto fx = ppc_f32(x);
        const f32 prev_half = math::bit_cast<f32>(u32(0x3EFFFFFFu));
        traits::ppc_f32_t bias;
        if constexpr (has_vsx<ISA>)
            bias = vec_cpsgn(fx, vec_splats(prev_half));
        else
            bias = as<traits::ppc_f32_t>(vec_or(vec_and(ppc_u32(fx), vec_splats(0x80000000u)), vec_splats(u32(0x3EFFFFFFu))));
        const auto rounded = vec_trunc(vec_add(fx, bias));
        const auto in_range = vec_cmplt(vec_abs(fx), vec_splats(8388608.0f));
        return as<V>(vec_sel(fx, rounded, in_range));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto dx = ppc_f64(x);
        const f64 prev_half = math::bit_cast<f64>(u64(0x3FDFFFFFFFFFFFFFull));
        const auto rounded = vec_trunc(vec_add(dx, vec_cpsgn(dx, vec_splats(prev_half))));
        const auto in_range = vec_cmplt(vec_abs(dx), vec_splats(4503599627370496.0));
        return as<V>(vec_sel(dx, rounded, in_range));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V round_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(round_<ISA, T>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V round_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(round_<ISA, T>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
