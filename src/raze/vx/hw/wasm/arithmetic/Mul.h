#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_MUL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_MUL_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V mul_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        return wasm_f32x4_mul(x, y);
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return wasm_f64x2_mul(x, y);
    }
    else if constexpr (sizeof(T) == 1) {
        const v128_t lo = wasm_u16x8_extmul_low_u8x16(x, y);
        const v128_t hi = wasm_u16x8_extmul_high_u8x16(x, y);
        return wasm_i8x16_shuffle(lo, hi, 0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30);
    }
    else if constexpr (sizeof(T) == 2) {
        return wasm_i16x8_mul(x, y);
    }
    else if constexpr (sizeof(T) == 4) {
        return wasm_i32x4_mul(x, y);
    }
    else {
        return wasm_i64x2_mul(x, y);
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V mul_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_selectz_raw(mul_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V mul_(wasm_tag, V x, V y, M mask, V src) noexcept {
    return wasm_select_raw(mul_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
