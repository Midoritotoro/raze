#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_RSQRT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_RSQRT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/arithmetic/Sqrt.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V>
raze_nodiscard raze_always_inline V rsqrt_(ppc_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = ppc_f32(x);
        if constexpr (Raw) {
            const auto e = vec_rsqrte(a);
            const auto half = vec_splats(0.5f);
            const auto one = vec_splats(1.0f);
            return as<V>(vec_madd(e, vec_madd(vec_nmsub(a, vec_mul(e, e), one), half, one), vec_splats(0.0f)));
        }
        else if constexpr (has_vsx<ISA>) {
            return as<V>(vec_div(vec_splats(1.0f), vec_sqrt(a)));
        }
        else {
            const auto sq = ppc_f32(sqrt_<ISA, f32>(ppc_tag{}, x));
            return as<V>(traits::ppc_f32_t{ 1.0f / sq[0], 1.0f / sq[1], 1.0f / sq[2], 1.0f / sq[3] });
        }
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto a = ppc_f64(x);
        if constexpr (Raw) {
            const auto e = vec_rsqrte(a);
            const auto half = vec_splats(0.5);
            const auto one = vec_splats(1.0);
            return as<V>(vec_mul(e, vec_madd(vec_nmsub(a, vec_mul(e, e), one), half, one)));
        }
        else {
            return as<V>(vec_div(vec_splats(1.0), vec_sqrt(a)));
        }
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(rsqrt_<ISA, T, Raw>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(rsqrt_<ISA, T, Raw>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

