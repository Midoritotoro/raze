#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKNOT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline M mask_not_(wasm_tag, M x) noexcept {
    return wasm_v128_not(x);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(wasm_tag, M x, ControlMask mask) noexcept {
    return wasm_v128_andnot(mask, x);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(wasm_tag, M x, ControlMask mask, M src) noexcept {
    return wasm_v128_bitselect(wasm_v128_not(x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
