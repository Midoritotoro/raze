#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_SLIDERIGHT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/ppc/mask/operations/BitLeftShift.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline M slide_right_(ppc_tag, M x, i32 shift) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(sizeof(V) / sizeof(T)), T>(ppc_tag{}, x, shift);
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_right_(ppc_tag, M x, std::integral_constant<i32, Shift>) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(sizeof(V) / sizeof(T)), T>(ppc_tag{}, x, Shift);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

