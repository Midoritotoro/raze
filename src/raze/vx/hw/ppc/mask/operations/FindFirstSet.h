#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FINDFIRSTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FINDFIRSTSET_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/ToBitmask.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, ppc_mask_type M>
raze_nodiscard raze_always_inline i32 find_first_set_(ppc_tag, M x) noexcept {
    return math::ctz_n_bits<ISA, N, Unsafe>(ppc_to_bitmask_impl<ISA, T>(x));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, ppc_mask_type M, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_first_set_(ppc_tag, M x, ControlMask mask) noexcept {
    return math::ctz_n_bits<ISA, N, Unsafe>(ppc_to_bitmask_impl<ISA, T>(mask_and_<ISA, T>(ppc_tag{}, x, as<M>(mask))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

