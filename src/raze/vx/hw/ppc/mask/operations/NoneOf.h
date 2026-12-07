#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_NONEOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_NONEOF_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/AnyOf.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline bool none_of_(ppc_tag, M x) noexcept {
    return !any_of_<ISA, T>(ppc_tag{}, x);
}

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline bool none_of_(ppc_tag, M x, ControlMask mask) noexcept {
    return !any_of_<ISA, T>(ppc_tag{}, x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

