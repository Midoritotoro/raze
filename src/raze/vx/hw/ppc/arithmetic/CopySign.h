#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V copysign_(ppc_tag, V mag, V sgn) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (has_vsx<ISA>)
            return as<V>(vec_cpsgn(ppc_f32(sgn), ppc_f32(mag)));
        else
            return as<V>(vec_sel(ppc_u32(mag), ppc_u32(sgn), vec_splats(0x80000000u)));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<V>(vec_cpsgn(ppc_f64(sgn), ppc_f64(mag)));
#else
        return mag;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V copysign_(ppc_tag, V mag, V sgn, M mask) noexcept {
    return ppc_selectz_raw(copysign_<ISA, T>(ppc_tag{}, mag, sgn), mask);
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V copysign_(ppc_tag, V mag, V sgn, M mask, V src) noexcept {
    return ppc_select_raw(copysign_<ISA, T>(ppc_tag{}, mag, sgn), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

