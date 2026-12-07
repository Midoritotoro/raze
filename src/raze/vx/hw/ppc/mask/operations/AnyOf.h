#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(ppc_tag, M x) noexcept {
    return vec_any_ne(ppc_u32(x), as<traits::ppc_u32_t>(ppc_zero_u8()));
}

template <arch::ISA ISA, arithmetic_type T, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(ppc_tag, M x, ControlMask mask) noexcept {
    return any_of_<ISA, T>(ppc_tag{}, mask_and_<ISA, T>(ppc_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

