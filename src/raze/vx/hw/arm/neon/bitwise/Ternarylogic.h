#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(armneon_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
    const auto ux = neon_u8(x);
    const auto uy = neon_u8(y);
    const auto uz = neon_u8(z);

    if constexpr (Op == 0xCA)      return as<V>(vbslq_u8(ux, uy, uz));
    else if constexpr (Op == 0xAC) return as<V>(vbslq_u8(ux, uz, uy));
    else if constexpr (Op == 0xE4) return as<V>(vbslq_u8(uz, ux, uy));
    else if constexpr (Op == 0xD8) return as<V>(vbslq_u8(uz, uy, ux));
    else if constexpr (Op == 0xB8) return as<V>(vbslq_u8(uy, uz, ux));
    else if constexpr (Op == 0xE2) return as<V>(vbslq_u8(uy, ux, uz));
    else if constexpr (Op == 0xF3) return as<V>(vornq_u8(ux, uy));
    else if constexpr (Op == 0xF5) return as<V>(vornq_u8(ux, uz));
    else if constexpr (Op == 0xCF) return as<V>(vornq_u8(uy, ux));
    else if constexpr (Op == 0xDD) return as<V>(vornq_u8(uy, uz));
    else if constexpr (Op == 0xAF) return as<V>(vornq_u8(uz, ux));
    else if constexpr (Op == 0xBB) return as<V>(vornq_u8(uz, uy));
    else {
        return as<V>(ternarylogic_emulated_(ux, uy, uz, op,
            [] (uint8x16_t a, uint8x16_t b) raze_always_inline_lambda { return vorrq_u8(a, b); },
            [] (uint8x16_t a, uint8x16_t b) raze_always_inline_lambda { return veorq_u8(a, b); },
            [] (uint8x16_t a, uint8x16_t b) raze_always_inline_lambda { return vandq_u8(a, b); },
            [] (uint8x16_t a, uint8x16_t b) raze_always_inline_lambda { return vbicq_u8(b, a); },
            [] (uint8x16_t a)               raze_always_inline_lambda { return vmvnq_u8(a); },
            [] ()                           raze_always_inline_lambda { return vdupq_n_u8(0); }));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, u8 Op, neon_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(armneon_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return neon_selectz_raw(ternarylogic_<ISA, T>(armneon_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, u8 Op, neon_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(armneon_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return neon_select_raw(ternarylogic_<ISA, T>(armneon_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_TERNARYLOGIC_H_
