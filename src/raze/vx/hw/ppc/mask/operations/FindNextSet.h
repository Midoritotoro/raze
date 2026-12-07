#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/ToBitmask.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, ppc_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(ppc_tag, M x, u32 shift) noexcept {
    const auto mask = ppc_to_bitmask_impl<ISA, T>(x);
    using Mask = decltype(mask);
    const Mask mask_after = (shift == 0) ? mask : ((shift >= N) ? Mask(0) : static_cast<Mask>(mask & static_cast<Mask>(Mask(~0) << shift)));
    return math::ctz_n_bits<ISA, N, Unsafe>(mask_after);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

