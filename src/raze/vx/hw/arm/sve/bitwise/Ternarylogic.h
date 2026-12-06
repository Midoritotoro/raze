#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(armsve_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
#if RAZE_HAS_SVE2_SUPPORT
    if constexpr (has_sve2<ISA>) {
        const auto ux = sve_u64(x);
        const auto uy = sve_u64(y);
        const auto uz = sve_u64(z);
        if constexpr (Op == 0xCA)      return sve_ret<V>(svbsl_u64(uy, uz, ux));
        else if constexpr (Op == 0xAC) return sve_ret<V>(svbsl_u64(uz, uy, ux));
        else if constexpr (Op == 0xE4) return sve_ret<V>(svbsl_u64(ux, uy, uz));
        else if constexpr (Op == 0xD8) return sve_ret<V>(svbsl_u64(uy, ux, uz));
        else if constexpr (Op == 0xB8) return sve_ret<V>(svbsl_u64(uz, ux, uy));
        else if constexpr (Op == 0xE2) return sve_ret<V>(svbsl_u64(ux, uz, uy));
        else if constexpr (Op == 0x96) return sve_ret<V>(sveor3_u64(ux, uy, uz));
        else if constexpr (Op == 0x9A) return sve_ret<V>(svbcax_u64(uz, ux, uy));
        else if constexpr (Op == 0x9C) return sve_ret<V>(svbcax_u64(uy, ux, uz));
        else if constexpr (Op == 0xA6) return sve_ret<V>(svbcax_u64(uz, uy, ux));
        else if constexpr (Op == 0xC6) return sve_ret<V>(svbcax_u64(uy, uz, ux));
        else if constexpr (Op == 0xB4) return sve_ret<V>(svbcax_u64(ux, uz, uy));
        else if constexpr (Op == 0xD2) return sve_ret<V>(svbcax_u64(ux, uy, uz));
    }
#endif
    return sve_ret<V>(ternarylogic_emulated_(sve_u8(x), sve_u8(y), sve_u8(z), op,
        [] (traits::sve_u8_t a, traits::sve_u8_t b) raze_always_inline_lambda -> traits::sve_u8_t { return svorr_u8_x(svptrue_b8(), a, b); },
        [] (traits::sve_u8_t a, traits::sve_u8_t b) raze_always_inline_lambda -> traits::sve_u8_t { return sveor_u8_x(svptrue_b8(), a, b); },
        [] (traits::sve_u8_t a, traits::sve_u8_t b) raze_always_inline_lambda -> traits::sve_u8_t { return svand_u8_x(svptrue_b8(), a, b); },
        [] (traits::sve_u8_t a, traits::sve_u8_t b) raze_always_inline_lambda -> traits::sve_u8_t { return svbic_u8_x(svptrue_b8(), b, a); },
        [] (traits::sve_u8_t a)                 raze_always_inline_lambda -> traits::sve_u8_t { return svnot_u8_x(svptrue_b8(), a); },
        [] ()                                   raze_always_inline_lambda -> traits::sve_u8_t { return svdup_n_u8(0); }));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, u8 Op, sve_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(armsve_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return sve_selectz_raw(ternarylogic_<ISA, T>(armsve_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, u8 Op, sve_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(armsve_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return sve_select_raw<T>(ternarylogic_<ISA, T>(armsve_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_TERNARYLOGIC_H_
