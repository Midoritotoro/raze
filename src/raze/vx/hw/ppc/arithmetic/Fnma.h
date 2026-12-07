#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_FNMA_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_FNMA_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V fnma_(ppc_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vec_nmsub(ppc_f32(x), ppc_f32(y), ppc_f32(z)));
#if RAZE_HAS_VSX_SUPPORT
    else                                  return as<V>(vec_nmsub(ppc_f64(x), ppc_f64(y), ppc_f64(z)));
#else
    else                                  return x;
#endif
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V fnma_(ppc_tag, V x, V y, V z, M mask) noexcept {
    return ppc_selectz_raw(fnma_<ISA, T>(ppc_tag{}, x, y, z), mask);
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V fnma_(ppc_tag, V x, V y, V z, M mask, V src) noexcept {
    return ppc_select_raw(fnma_<ISA, T>(ppc_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

