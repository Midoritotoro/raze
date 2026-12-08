#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISNOTFINITE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISNOTFINITE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/compare/IsFinite.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> is_not_finite_(wasm_tag, V x) noexcept {
    return wasm_v128_not(is_finite_<ISA, T>(wasm_tag{}, x));
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto is_not_finite_(wasm_tag, V x, M mask) noexcept {
    return wasm_v128_and(is_not_finite_<ISA, T>(wasm_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
