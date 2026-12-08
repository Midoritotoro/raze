#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISNAN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISNAN_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> is_nan_(wasm_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_ne(x, x);
    else                                  return wasm_f64x2_ne(x, x);
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto is_nan_(wasm_tag, V x, M mask) noexcept {
    return wasm_v128_and(is_nan_<ISA, T>(wasm_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
