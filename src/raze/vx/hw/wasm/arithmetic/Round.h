#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_ROUND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_ROUND_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <raze/math/BitCast.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V round_(wasm_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const v128_t sgn = wasm_u32x4_splat(0x80000000u);
        const v128_t bias = wasm_v128_or(wasm_v128_and(x, sgn), wasm_u32x4_splat(0x3EFFFFFFu));
        const v128_t rounded = wasm_f32x4_trunc(wasm_f32x4_add(x, bias));
        const v128_t in_range = wasm_f32x4_lt(wasm_f32x4_abs(x), wasm_f32x4_splat(8388608.0f));
        return wasm_v128_bitselect(rounded, x, in_range);
    }
    else {
        const v128_t sgn = wasm_u64x2_splat(0x8000000000000000ull);
        const v128_t bias = wasm_v128_or(wasm_v128_and(x, sgn), wasm_u64x2_splat(0x3FDFFFFFFFFFFFFFull));
        const v128_t rounded = wasm_f64x2_trunc(wasm_f64x2_add(x, bias));
        const v128_t in_range = wasm_f64x2_lt(wasm_f64x2_abs(x), wasm_f64x2_splat(4503599627370496.0));
        return wasm_v128_bitselect(rounded, x, in_range);
    }
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V round_(wasm_tag, V x, M mask) noexcept {
    return wasm_selectz_raw(round_<ISA, T>(wasm_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V round_(wasm_tag, V x, M mask, V src) noexcept {
    return wasm_select_raw(round_<ISA, T>(wasm_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
