#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_ZERO_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V zero_(ppc_tag) noexcept {
    return as<V>(ppc_zero_u8());
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V zero_(ppc_tag, M) noexcept {
    return zero_<ISA, V, T>(ppc_tag{});
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V zero_(ppc_tag, M mask, V src) noexcept {
    return ppc_select_raw(zero_<ISA, V, T>(ppc_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

