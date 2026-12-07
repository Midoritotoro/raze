#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKNOT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline M mask_not_(ppc_tag, M x) noexcept {
    const auto u = ppc_u8(x);
    return as<M>(vec_nor(u, u));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(ppc_tag, M x, ControlMask mask) noexcept {
    return as<M>(vec_andc(ppc_u8(mask), ppc_u8(x)));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(ppc_tag, M x, ControlMask mask, M src) noexcept {
    const auto u = ppc_u8(x);
    return as<M>(vec_sel(ppc_u8(src), vec_nor(u, u), ppc_u8(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

