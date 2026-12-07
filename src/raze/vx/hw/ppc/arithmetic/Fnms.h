#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_FNMS_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V fnms_(ppc_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (has_vsx<ISA>)
            return as<V>(vec_nmadd(ppc_f32(x), ppc_f32(y), ppc_f32(z)));
        else
            return as<V>(vec_nmsub(ppc_f32(x), ppc_f32(y), as<traits::ppc_f32_t>(vec_xor(ppc_u32(z), vec_splats(0x80000000u)))));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<V>(vec_nmadd(ppc_f64(x), ppc_f64(y), ppc_f64(z)));
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V fnms_(ppc_tag, V x, V y, V z, M mask) noexcept {
    return ppc_selectz_raw(fnms_<ISA, T>(ppc_tag{}, x, y, z), mask);
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V fnms_(ppc_tag, V x, V y, V z, M mask, V src) noexcept {
    return ppc_select_raw(fnms_<ISA, T>(ppc_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

