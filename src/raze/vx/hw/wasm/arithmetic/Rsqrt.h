#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_RSQRT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_RSQRT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, wasm_intrin_type V>
raze_nodiscard raze_always_inline V rsqrt_(wasm_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_div(wasm_f32x4_splat(1.0f), wasm_f32x4_sqrt(x));
    else                                  return wasm_f64x2_div(wasm_f64x2_splat(1.0), wasm_f64x2_sqrt(x));
}

template <arch::ISA ISA, std::floating_point T, bool Raw, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(wasm_tag, V x, M mask) noexcept {
    return wasm_selectz_raw(rsqrt_<ISA, T, Raw>(wasm_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(wasm_tag, V x, M mask, V src) noexcept {
    return wasm_select_raw(rsqrt_<ISA, T, Raw>(wasm_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
