#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskBroadcast.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline M mask_rshift_(ppc_tag, M x, i32 shift) noexcept {
    if (shift <= 0)
        return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    if (byte_shift >= 16)
        return mask_zero_<ISA, M>(ppc_tag{});
    const auto idx = vec_add(ppc_iota_u8(), vec_splats(static_cast<u8>(byte_shift)));
    return as<M>(vec_perm(ppc_u8(x), ppc_zero_u8(), idx));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

