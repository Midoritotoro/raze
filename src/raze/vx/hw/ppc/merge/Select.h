#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MERGE_SELECT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V select_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(x, mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V select_(ppc_tag, V x, V src, M mask) noexcept {
    return ppc_select_raw(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V select_zero_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

