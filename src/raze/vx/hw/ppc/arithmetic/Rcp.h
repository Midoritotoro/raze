#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_RCP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_RCP_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V>
raze_nodiscard raze_always_inline V rcp_(ppc_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = ppc_f32(x);
        if constexpr (Raw) {
            const auto e = vec_re(a);
            return as<V>(vec_mul(e, vec_nmsub(a, e, vec_splats(2.0f))));
        }
        else if constexpr (has_vsx<ISA>) {
            return as<V>(vec_div(vec_splats(1.0f), a));
        }
        else {
            return as<V>(traits::ppc_f32_t{ 1.0f / a[0], 1.0f / a[1], 1.0f / a[2], 1.0f / a[3] });
        }
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto a = ppc_f64(x);
        if constexpr (Raw) {
            const auto e = vec_re(a);
            return as<V>(vec_mul(e, vec_nmsub(a, e, vec_splats(2.0))));
        }
        else {
            return as<V>(vec_div(vec_splats(1.0), a));
        }
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rcp_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(rcp_<ISA, T, Raw>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V rcp_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(rcp_<ISA, T, Raw>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

