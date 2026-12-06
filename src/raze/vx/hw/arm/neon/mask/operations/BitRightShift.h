#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBroadcast.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M mask_rshift_(armneon_tag, M x, i32 shift) noexcept {
    if (shift <= 0) return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    if (byte_shift >= 16) return mask_zero_<ISA, M>(armneon_tag{});
    const auto idx = vaddq_u8(neon_iota_u8(), vdupq_n_u8(static_cast<u8>(byte_shift)));
    return as<M>(vqtbl1q_u8(neon_u8(x), idx));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_BITRIGHTSHIFT_H_
