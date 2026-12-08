#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> greater_equal_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        return wasm_f32x4_ge(x, y);
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return wasm_f64x2_ge(x, y);
    }
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return wasm_i8x16_ge(x, y);
        else if constexpr (sizeof(T) == 2) return wasm_i16x8_ge(x, y);
        else if constexpr (sizeof(T) == 4) return wasm_i32x4_ge(x, y);
        else                               return wasm_i64x2_ge(x, y);
    }
    else {
        if constexpr (sizeof(T) == 1)      return wasm_u8x16_ge(x, y);
        else if constexpr (sizeof(T) == 2) return wasm_u16x8_ge(x, y);
        else if constexpr (sizeof(T) == 4) return wasm_u32x4_ge(x, y);
        else {
            const v128_t bias = wasm_u64x2_splat(0x8000000000000000ull);
            return wasm_i64x2_ge(wasm_v128_xor(x, bias), wasm_v128_xor(y, bias));
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto greater_equal_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_v128_and(greater_equal_<ISA, T>(wasm_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
