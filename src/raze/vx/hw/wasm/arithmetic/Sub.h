#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_SUB_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_SUB_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V sub_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return wasm_f32x4_sub(x, y);
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_sub(x, y);
    else if constexpr (sizeof(T) == 1)         return wasm_i8x16_sub(x, y);
    else if constexpr (sizeof(T) == 2)         return wasm_i16x8_sub(x, y);
    else if constexpr (sizeof(T) == 4)         return wasm_i32x4_sub(x, y);
    else                                       return wasm_i64x2_sub(x, y);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V sub_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_selectz_raw(sub_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V sub_(wasm_tag, V x, V y, M mask, V src) noexcept {
    return wasm_select_raw(sub_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
