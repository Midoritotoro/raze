#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(ppc_tag, V x, V y) noexcept {
    return as<V>(vec_andc(ppc_u8(y), ppc_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_selectz_raw(bit_andnot_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(ppc_tag, V x, V y, M mask, V src) noexcept {
    return ppc_select_raw(bit_andnot_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

