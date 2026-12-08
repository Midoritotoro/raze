#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(wasm_tag) noexcept {
    return wasm_zero();
}

template <arch::ISA ISA, u32 N, wasm_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(wasm_tag, bool v) noexcept {
    return wasm_i8x16_splat(static_cast<i8>(-static_cast<i8>(v)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
