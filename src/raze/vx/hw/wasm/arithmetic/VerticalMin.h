#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_VERTICALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_VERTICALMIN_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/compare/Greater.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V vertical_min_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
#if RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT
        if constexpr (has_wasm_relaxed_simd<ISA>)
            return wasm_f32x4_relaxed_min(x, y);
        else
#endif
        return wasm_f32x4_pmin(y, x);
    }
    else if constexpr (std::is_same_v<T, f64>) {
#if RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT
        if constexpr (has_wasm_relaxed_simd<ISA>)
            return wasm_f64x2_relaxed_min(x, y);
        else
#endif
        return wasm_f64x2_pmin(y, x);
    }
    else if constexpr (sizeof(T) == 8) {
        return wasm_v128_bitselect(y, x, greater_<ISA, T>(wasm_tag{}, x, y));
    }
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return wasm_i8x16_min(x, y);
        else if constexpr (sizeof(T) == 2) return wasm_i16x8_min(x, y);
        else                               return wasm_i32x4_min(x, y);
    }
    else {
        if constexpr (sizeof(T) == 1)      return wasm_u8x16_min(x, y);
        else if constexpr (sizeof(T) == 2) return wasm_u16x8_min(x, y);
        else                               return wasm_u32x4_min(x, y);
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_selectz_raw(vertical_min_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(wasm_tag, V x, V y, M mask, V src) noexcept {
    return wasm_select_raw(vertical_min_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
