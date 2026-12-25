#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V add_sat_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_add(x, y);
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_add(x, y);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return wasm_i8x16_add_sat(x, y);
    else if constexpr (sizeof(T) == 1) return wasm_u8x16_add_sat(x, y);
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return wasm_i16x8_add_sat(x, y);
    else if constexpr (sizeof(T) == 2) return wasm_u16x8_add_sat(x, y);
    else return add_sat_<ISA, T>(cpu_tag{}, x, y);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V sub_sat_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_sub(x, y);
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_sub(x, y);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return wasm_i8x16_sub_sat(x, y);
    else if constexpr (sizeof(T) == 1) return wasm_u8x16_sub_sat(x, y);
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return wasm_i16x8_sub_sat(x, y);
    else if constexpr (sizeof(T) == 2) return wasm_u16x8_sub_sat(x, y);
    else return sub_sat_<ISA, T>(cpu_tag{}, x, y);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V mul_sat_(wasm_tag, V x, V y) noexcept { return mul_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(wasm_tag, V x, V y) noexcept { return div_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(wasm_tag, V x, T y) noexcept { return div_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V negate_sat_(wasm_tag, V x) noexcept {
    if constexpr (std::is_integral_v<T> && sizeof(T) <= 2) return sub_sat_<ISA, T>(wasm_tag{}, wasm_zero(), x);
    else return negate_sat_<ISA, T>(cpu_tag{}, x);
}
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V abs_sat_(wasm_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>) return x;
    else if constexpr (sizeof(T) == 1) return wasm_i8x16_max(x, wasm_i8x16_sub_sat(wasm_zero(), x));
    else if constexpr (sizeof(T) == 2) return wasm_i16x8_max(x, wasm_i16x8_sub_sat(wasm_zero(), x));
    else return abs_sat_<ISA, T>(cpu_tag{}, x);
}
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V fma_sat_(wasm_tag, V x, V y, V z) noexcept { return fma_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V fms_sat_(wasm_tag, V x, V y, V z) noexcept { return fms_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(wasm_tag, V x, u32 shift) noexcept { return left_shift_sat_<ISA, T>(cpu_tag{}, x, shift); }

#define RAZE_WASM_SAT_MASK_B(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask) noexcept {                               \
    return wasm_selectz_raw(NAME<ISA, T>(wasm_tag{}, x, y), mask);                                            \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, M mask, V src) noexcept {                        \
    return wasm_select_raw(NAME<ISA, T>(wasm_tag{}, x, y), src, mask);                                        \
}
#define RAZE_WASM_SAT_MASK_U(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask) noexcept {                                    \
    return wasm_selectz_raw(NAME<ISA, T>(wasm_tag{}, x), mask);                                               \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, M mask, V src) noexcept {                             \
    return wasm_select_raw(NAME<ISA, T>(wasm_tag{}, x), src, mask);                                           \
}
#define RAZE_WASM_SAT_MASK_T(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, V z, M mask) noexcept {                          \
    return wasm_selectz_raw(NAME<ISA, T>(wasm_tag{}, x, y, z), mask);                                         \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(wasm_tag, V x, V y, V z, M mask, V src) noexcept {                   \
    return wasm_select_raw(NAME<ISA, T>(wasm_tag{}, x, y, z), src, mask);                                     \
}

RAZE_WASM_SAT_MASK_B(add_sat_) RAZE_WASM_SAT_MASK_B(sub_sat_) RAZE_WASM_SAT_MASK_B(mul_sat_) RAZE_WASM_SAT_MASK_B(div_sat_)
RAZE_WASM_SAT_MASK_U(negate_sat_) RAZE_WASM_SAT_MASK_U(abs_sat_)
RAZE_WASM_SAT_MASK_T(fma_sat_) RAZE_WASM_SAT_MASK_T(fms_sat_)
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(wasm_tag, V x, T y, M mask) noexcept { return wasm_selectz_raw(div_sat_<ISA, T>(wasm_tag{}, x, y), mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(wasm_tag, V x, T y, M mask, V src) noexcept { return wasm_select_raw(div_sat_<ISA, T>(wasm_tag{}, x, y), src, mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(wasm_tag, V x, u32 shift, M mask) noexcept { return wasm_selectz_raw(left_shift_sat_<ISA, T>(wasm_tag{}, x, shift), mask); }
template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(wasm_tag, V x, u32 shift, M mask, V src) noexcept { return wasm_select_raw(left_shift_sat_<ISA, T>(wasm_tag{}, x, shift), src, mask); }

#undef RAZE_WASM_SAT_MASK_B
#undef RAZE_WASM_SAT_MASK_U
#undef RAZE_WASM_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif
#endif
