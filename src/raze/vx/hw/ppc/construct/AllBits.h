#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_ALLBITS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_ALLBITS_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V all_bits_(ppc_tag) noexcept {
    return as<V>(ppc_allones_u8());
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(ppc_tag, M mask) noexcept {
    return as<V>(mask);
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(ppc_tag, M mask, V src) noexcept {
    return ppc_select_raw(all_bits_<ISA, V, T>(ppc_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

