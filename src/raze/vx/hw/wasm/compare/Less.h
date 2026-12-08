#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_LESS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_LESS_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/compare/Greater.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> less_(wasm_tag, V x, V y) noexcept {
    return greater_<ISA, T>(wasm_tag{}, y, x);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto less_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_v128_and(less_<ISA, T>(wasm_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
