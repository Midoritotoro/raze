#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MERGE_SELECT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V select_(wasm_tag, V x, M mask) noexcept {
    return wasm_selectz_raw(x, mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V select_(wasm_tag, V x, V src, M mask) noexcept {
    return wasm_select_raw(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V select_zero_(wasm_tag, V x, M mask) noexcept {
    return wasm_selectz_raw(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
