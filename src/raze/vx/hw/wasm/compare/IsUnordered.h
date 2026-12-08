#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISUNORDERED_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> is_unordered_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)
        return wasm_v128_or(wasm_f32x4_ne(x, x), wasm_f32x4_ne(y, y));
    else
        return wasm_v128_or(wasm_f64x2_ne(x, x), wasm_f64x2_ne(y, y));
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto is_unordered_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_v128_and(is_unordered_<ISA, T>(wasm_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
