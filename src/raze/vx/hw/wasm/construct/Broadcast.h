#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_CONSTRUCT_BROADCAST_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(wasm_tag, T value) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return wasm_f32x4_splat(value);
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_splat(value);
    else if constexpr (sizeof(T) == 1)         return wasm_u8x16_splat(static_cast<u8>(value));
    else if constexpr (sizeof(T) == 2)         return wasm_u16x8_splat(static_cast<u16>(value));
    else if constexpr (sizeof(T) == 4)         return wasm_u32x4_splat(static_cast<u32>(value));
    else                                       return wasm_u64x2_splat(static_cast<u64>(value));
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(wasm_tag, T value, M mask) noexcept {
    return wasm_selectz_raw(broadcast_<ISA, V, T>(wasm_tag{}, value), mask);
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(wasm_tag, T value, M mask, V src) noexcept {
    return wasm_select_raw(broadcast_<ISA, V, T>(wasm_tag{}, value), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
