#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    const auto ux = neon_u8(x);
    const auto uy = neon_u8(y);
    const auto uz = neon_u8(z);

    if constexpr (Op == 0xCA)      return as<M>(vbslq_u8(ux, uy, uz));
    else if constexpr (Op == 0xAC) return as<M>(vbslq_u8(ux, uz, uy));
    else if constexpr (Op == 0xE4) return as<M>(vbslq_u8(uz, ux, uy));
    else if constexpr (Op == 0xD8) return as<M>(vbslq_u8(uz, uy, ux));
    else if constexpr (Op == 0xB8) return as<M>(vbslq_u8(uy, uz, ux));
    else if constexpr (Op == 0xE2) return as<M>(vbslq_u8(uy, ux, uz));
    else if constexpr (Op == 0xF3) return as<M>(vornq_u8(ux, uy));
    else if constexpr (Op == 0xF5) return as<M>(vornq_u8(ux, uz));
    else if constexpr (Op == 0xCF) return as<M>(vornq_u8(uy, ux));
    else if constexpr (Op == 0xDD) return as<M>(vornq_u8(uy, uz));
    else if constexpr (Op == 0xAF) return as<M>(vornq_u8(uz, ux));
    else if constexpr (Op == 0xBB) return as<M>(vornq_u8(uz, uy));
    else {
        return ternarylogic_emulated_(x, y, z, op,
            [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(armneon_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(armneon_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(armneon_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(armneon_tag{}, a, b); },
            [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(armneon_tag{}, a); },
            [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(armneon_tag{}); });
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(armneon_tag{}, mask_ternarylogic_<ISA, N, T>(armneon_tag{}, x, y, z, op), as<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, u8 Op, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(armneon_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(armneon_tag{}, mask_ternarylogic_<ISA, N, T>(armneon_tag{}, x, y, z, op), src, as<M>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
