#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(ppc_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p10<ISA>) {
        return ppc_xxeval<Op>(x, y, z);
    }
    else
#endif
    {
        const auto ux = ppc_u8(x);
        const auto uy = ppc_u8(y);
        const auto uz = ppc_u8(z);

        if constexpr (Op == 0xCA)      return as<V>(vec_sel(uz, uy, ux));
        else if constexpr (Op == 0xAC) return as<V>(vec_sel(uy, uz, ux));
        else if constexpr (Op == 0xE4) return as<V>(vec_sel(uy, ux, uz));
        else if constexpr (Op == 0xD8) return as<V>(vec_sel(ux, uy, uz));
        else if constexpr (Op == 0xB8) return as<V>(vec_sel(ux, uz, uy));
        else if constexpr (Op == 0xE2) return as<V>(vec_sel(uz, ux, uy));
        else if constexpr (Op == 0xF3 && has_vsx_p8<ISA>) return as<V>(vec_orc(ux, uy));
        else if constexpr (Op == 0xF5 && has_vsx_p8<ISA>) return as<V>(vec_orc(ux, uz));
        else if constexpr (Op == 0xCF && has_vsx_p8<ISA>) return as<V>(vec_orc(uy, ux));
        else if constexpr (Op == 0xDD && has_vsx_p8<ISA>) return as<V>(vec_orc(uy, uz));
        else if constexpr (Op == 0xAF && has_vsx_p8<ISA>) return as<V>(vec_orc(uz, ux));
        else if constexpr (Op == 0xBB && has_vsx_p8<ISA>) return as<V>(vec_orc(uz, uy));
        else {
            return as<V>(ternarylogic_emulated_(ux, uy, uz, op,
                [] (traits::ppc_u8_t a, traits::ppc_u8_t b) raze_always_inline_lambda { return vec_or(a, b); },
                [] (traits::ppc_u8_t a, traits::ppc_u8_t b) raze_always_inline_lambda { return vec_xor(a, b); },
                [] (traits::ppc_u8_t a, traits::ppc_u8_t b) raze_always_inline_lambda { return vec_and(a, b); },
                [] (traits::ppc_u8_t a, traits::ppc_u8_t b) raze_always_inline_lambda { return vec_andc(b, a); },
                [] (traits::ppc_u8_t a)                   raze_always_inline_lambda { return vec_nor(a, a); },
                [] ()                                     raze_always_inline_lambda { return ppc_zero_u8(); }));
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, u8 Op, ppc_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(ppc_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return ppc_selectz_raw(ternarylogic_<ISA, T>(ppc_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, u8 Op, ppc_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(ppc_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return ppc_select_raw(ternarylogic_<ISA, T>(ppc_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
