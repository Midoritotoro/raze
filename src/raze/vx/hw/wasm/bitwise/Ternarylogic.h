#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_TERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_TERNARYLOGIC_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(wasm_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
    if constexpr (Op == 0xCA)      return wasm_v128_bitselect(y, z, x);
    else if constexpr (Op == 0xAC) return wasm_v128_bitselect(z, y, x);
    else if constexpr (Op == 0xE4) return wasm_v128_bitselect(x, y, z);
    else if constexpr (Op == 0xD8) return wasm_v128_bitselect(y, x, z);
    else if constexpr (Op == 0xB8) return wasm_v128_bitselect(z, x, y);
    else if constexpr (Op == 0xE2) return wasm_v128_bitselect(x, z, y);
    else {
        return ternarylogic_emulated_(x, y, z, op,
            [] (v128_t a, v128_t b) raze_always_inline_lambda { return wasm_v128_or(a, b); },
            [] (v128_t a, v128_t b) raze_always_inline_lambda { return wasm_v128_xor(a, b); },
            [] (v128_t a, v128_t b) raze_always_inline_lambda { return wasm_v128_and(a, b); },
            [] (v128_t a, v128_t b) raze_always_inline_lambda { return wasm_v128_andnot(b, a); },
            [] (v128_t a)           raze_always_inline_lambda { return wasm_v128_not(a); },
            [] ()                   raze_always_inline_lambda { return wasm_zero(); });
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, u8 Op, wasm_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(wasm_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return wasm_selectz_raw(ternarylogic_<ISA, T>(wasm_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, u8 Op, wasm_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(wasm_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return wasm_select_raw(ternarylogic_<ISA, T>(wasm_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
