#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_SLIDERIGHT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/wasm/mask/operations/BitLeftShift.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline M slide_right_(wasm_tag, M x, i32 shift) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(16 / sizeof(T)), T>(wasm_tag{}, x, shift);
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M, i32 Shift>
raze_nodiscard raze_always_inline M slide_right_(wasm_tag, M x, std::integral_constant<i32, Shift>) noexcept {
    return mask_lshift_<ISA, static_cast<u32>(16 / sizeof(T)), T>(wasm_tag{}, x, Shift);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
