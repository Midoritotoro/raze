#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V abs_(wasm_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>)       return x;
    else if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_abs(x);
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_abs(x);
    else if constexpr (sizeof(T) == 1)         return wasm_i8x16_abs(x);
    else if constexpr (sizeof(T) == 2)         return wasm_i16x8_abs(x);
    else if constexpr (sizeof(T) == 4)         return wasm_i32x4_abs(x);
    else                                       return wasm_i64x2_abs(x);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V abs_(wasm_tag, V x, M mask) noexcept {
    return wasm_selectz_raw(abs_<ISA, T>(wasm_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V abs_(wasm_tag, V x, M mask, V src) noexcept {
    return wasm_select_raw(abs_<ISA, T>(wasm_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
