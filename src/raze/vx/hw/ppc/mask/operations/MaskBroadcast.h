#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(ppc_tag) noexcept {
    return as<M>(ppc_zero_u8());
}

template <arch::ISA ISA, u32 N, ppc_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(ppc_tag, bool v) noexcept {
    return as<M>(vec_splats(static_cast<u8>(-static_cast<i8>(v))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

