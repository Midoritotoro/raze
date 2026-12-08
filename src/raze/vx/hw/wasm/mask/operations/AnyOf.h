#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(wasm_tag, M x) noexcept {
    return wasm_v128_any_true(x);
}

template <arch::ISA ISA, arithmetic_type T, wasm_mask_type M, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(wasm_tag, M x, ControlMask mask) noexcept {
    return any_of_<ISA, T>(wasm_tag{}, mask_and_<ISA, T>(wasm_tag{}, x, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
