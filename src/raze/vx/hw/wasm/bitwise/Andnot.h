#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(wasm_tag, V x, V y) noexcept {
    return wasm_v128_andnot(y, x);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_selectz_raw(bit_andnot_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(wasm_tag, V x, V y, M mask, V src) noexcept {
    return wasm_select_raw(bit_andnot_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
