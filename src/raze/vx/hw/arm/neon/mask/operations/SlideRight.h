#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_SLIDERIGHT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/BitLeftShift.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline M slide_right_(armneon_tag, M x, i32 shift) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(sizeof(V) / sizeof(T)), T>(armneon_tag{}, x, shift);
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, neon_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_right_(armneon_tag, M x, std::integral_constant<i32, Shift>) noexcept {
    constexpr i32 N = static_cast<i32>(sizeof(V) / sizeof(T));
    if constexpr (Shift <= 0) return x;
    else if constexpr (Shift >= N) return mask_zero_<ISA, M>(armneon_tag{});
    else return as<M>(vextq_u8(vdupq_n_u8(0), neon_u8(x), static_cast<int>(16 - Shift * sizeof(T))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_SLIDERIGHT_H_
