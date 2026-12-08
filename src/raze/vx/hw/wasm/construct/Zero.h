#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_CONSTRUCT_ZERO_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V zero_(wasm_tag) noexcept {
    return wasm_zero();
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline V zero_(wasm_tag, M) noexcept {
    return zero_<ISA, V, T>(wasm_tag{});
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline V zero_(wasm_tag, M mask, V src) noexcept {
    return wasm_select_raw(zero_<ISA, V, T>(wasm_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
