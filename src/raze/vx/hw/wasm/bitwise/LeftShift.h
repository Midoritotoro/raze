#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_LEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_BITWISE_LEFTSHIFT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if (shift >= bits)
        return wasm_zero();
    if constexpr (sizeof(T) == 1)      return wasm_i8x16_shl(x, shift);
    else if constexpr (sizeof(T) == 2) return wasm_i16x8_shl(x, shift);
    else if constexpr (sizeof(T) == 4) return wasm_i32x4_shl(x, shift);
    else                               return wasm_i64x2_shl(x, shift);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, wasm_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0)
        return x;
    else if constexpr (static_cast<u64>(Shift) >= bits)
        return wasm_zero();
    else
        return left_shift_<ISA, T>(wasm_tag{}, x, static_cast<u32>(Shift));
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, u32 shift, M mask) noexcept {
    return wasm_selectz_raw(left_shift_<ISA, T>(wasm_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, u32 shift, M mask, V src) noexcept {
    return wasm_select_raw(left_shift_<ISA, T>(wasm_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return wasm_selectz_raw(left_shift_<ISA, T>(wasm_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(wasm_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return wasm_select_raw(left_shift_<ISA, T>(wasm_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
