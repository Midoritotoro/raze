#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V add_sat_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vaddq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vaddq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return as<V>(vqaddq_s8(neon_s8(x), neon_s8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vqaddq_s16(neon_s16(x), neon_s16(y)));
        else if constexpr (sizeof(T) == 4) return as<V>(vqaddq_s32(neon_s32(x), neon_s32(y)));
        else return as<V>(vqaddq_s64(neon_s64(x), neon_s64(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return as<V>(vqaddq_u8(neon_u8(x), neon_u8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vqaddq_u16(neon_u16(x), neon_u16(y)));
        else if constexpr (sizeof(T) == 4) return as<V>(vqaddq_u32(neon_u32(x), neon_u32(y)));
        else return as<V>(vqaddq_u64(neon_u64(x), neon_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V sub_sat_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vsubq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vsubq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return as<V>(vqsubq_s8(neon_s8(x), neon_s8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vqsubq_s16(neon_s16(x), neon_s16(y)));
        else if constexpr (sizeof(T) == 4) return as<V>(vqsubq_s32(neon_s32(x), neon_s32(y)));
        else return as<V>(vqsubq_s64(neon_s64(x), neon_s64(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return as<V>(vqsubq_u8(neon_u8(x), neon_u8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vqsubq_u16(neon_u16(x), neon_u16(y)));
        else if constexpr (sizeof(T) == 4) return as<V>(vqsubq_u32(neon_u32(x), neon_u32(y)));
        else return as<V>(vqsubq_u64(neon_u64(x), neon_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V mul_sat_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vmulq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vmulq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        const auto ax = neon_s8(x), ay = neon_s8(y);
        return as<V>(vcombine_s8(vqmovn_s16(vmull_s8(vget_low_s8(ax), vget_low_s8(ay))), vqmovn_s16(vmull_high_s8(ax, ay))));
    }
    else if constexpr (sizeof(T) == 1) {
        const auto ax = neon_u8(x), ay = neon_u8(y);
        return as<V>(vcombine_u8(vqmovn_u16(vmull_u8(vget_low_u8(ax), vget_low_u8(ay))), vqmovn_u16(vmull_high_u8(ax, ay))));
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        const auto ax = neon_s16(x), ay = neon_s16(y);
        return as<V>(vcombine_s16(vqmovn_s32(vmull_s16(vget_low_s16(ax), vget_low_s16(ay))), vqmovn_s32(vmull_high_s16(ax, ay))));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto ax = neon_u16(x), ay = neon_u16(y);
        return as<V>(vcombine_u16(vqmovn_u32(vmull_u16(vget_low_u16(ax), vget_low_u16(ay))), vqmovn_u32(vmull_high_u16(ax, ay))));
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        const auto ax = neon_s32(x), ay = neon_s32(y);
        return as<V>(vcombine_s32(vqmovn_s64(vmull_s32(vget_low_s32(ax), vget_low_s32(ay))), vqmovn_s64(vmull_high_s32(ax, ay))));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto ax = neon_u32(x), ay = neon_u32(y);
        return as<V>(vcombine_u32(vqmovn_u64(vmull_u32(vget_low_u32(ax), vget_low_u32(ay))), vqmovn_u64(vmull_high_u32(ax, ay))));
    }
    else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vdivq_f64(neon_f64(x), neon_f64(y)));
    else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, b); });
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(armneon_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), vdupq_n_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vdivq_f64(neon_f64(x), vdupq_n_f64(y)));
    else return div_sat_<ISA, T>(cpu_tag{}, x, y);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V negate_sat_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vnegq_f32(neon_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vnegq_f64(neon_f64(x)));
    else if constexpr (std::is_unsigned_v<T>) return as<V>(vdupq_n_u8(0));
    else if constexpr (sizeof(T) == 1) return as<V>(vqnegq_s8(neon_s8(x)));
    else if constexpr (sizeof(T) == 2) return as<V>(vqnegq_s16(neon_s16(x)));
    else if constexpr (sizeof(T) == 4) return as<V>(vqnegq_s32(neon_s32(x)));
    else return as<V>(vqnegq_s64(neon_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V abs_sat_(armneon_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>) return x;
    else if constexpr (std::is_same_v<T, f32>) return as<V>(vabsq_f32(neon_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vabsq_f64(neon_f64(x)));
    else if constexpr (sizeof(T) == 1) return as<V>(vqabsq_s8(neon_s8(x)));
    else if constexpr (sizeof(T) == 2) return as<V>(vqabsq_s16(neon_s16(x)));
    else if constexpr (sizeof(T) == 4) return as<V>(vqabsq_s32(neon_s32(x)));
    else return as<V>(vqabsq_s64(neon_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fma_sat_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmaq_f32(neon_f32(z), neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vfmaq_f64(neon_f64(z), neon_f64(x), neon_f64(y)));
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fma_sat(a, b, c); });
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fms_sat_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmaq_f32(vnegq_f32(neon_f32(z)), neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vfmaq_f64(vnegq_f64(neon_f64(z)), neon_f64(x), neon_f64(y)));
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fms_sat(a, b, c); });
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(armneon_tag, V x, u32 shift) noexcept {
    if constexpr (std::floating_point<T>) return left_shift_sat_<ISA, T>(cpu_tag{}, x, shift);
    else {
        constexpr u32 W = sizeof(T) * 8;
        const int s = static_cast<int>(shift >= W ? W : shift);
        if constexpr (std::is_signed_v<T>) {
            if constexpr (sizeof(T) == 1) return as<V>(vqshlq_s8(neon_s8(x), vdupq_n_s8(static_cast<i8>(s))));
            else if constexpr (sizeof(T) == 2) return as<V>(vqshlq_s16(neon_s16(x), vdupq_n_s16(static_cast<i16>(s))));
            else if constexpr (sizeof(T) == 4) return as<V>(vqshlq_s32(neon_s32(x), vdupq_n_s32(static_cast<i32>(s))));
            else return as<V>(vqshlq_s64(neon_s64(x), vdupq_n_s64(static_cast<i64>(s))));
        }
        else {
            if constexpr (sizeof(T) == 1) return as<V>(vqshlq_u8(neon_u8(x), vdupq_n_s8(static_cast<i8>(s))));
            else if constexpr (sizeof(T) == 2) return as<V>(vqshlq_u16(neon_u16(x), vdupq_n_s16(static_cast<i16>(s))));
            else if constexpr (sizeof(T) == 4) return as<V>(vqshlq_u32(neon_u32(x), vdupq_n_s32(static_cast<i32>(s))));
            else return as<V>(vqshlq_u64(neon_u64(x), vdupq_n_s64(static_cast<i64>(s))));
        }
    }
}

#define RAZE_NEON_SAT_MASK_B(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask) noexcept {                            \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y), mask);                                         \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask, V src) noexcept {                     \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y), src, mask);                                     \
}
#define RAZE_NEON_SAT_MASK_U(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask) noexcept {                                 \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x), mask);                                            \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask, V src) noexcept {                          \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x), src, mask);                                        \
}
#define RAZE_NEON_SAT_MASK_T(NAME)                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, V z, M mask) noexcept {                       \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y, z), mask);                                      \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                             \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, V z, M mask, V src) noexcept {                \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y, z), src, mask);                                  \
}

RAZE_NEON_SAT_MASK_B(add_sat_) RAZE_NEON_SAT_MASK_B(sub_sat_) RAZE_NEON_SAT_MASK_B(mul_sat_) RAZE_NEON_SAT_MASK_B(div_sat_)
RAZE_NEON_SAT_MASK_U(negate_sat_) RAZE_NEON_SAT_MASK_U(abs_sat_)
RAZE_NEON_SAT_MASK_T(fma_sat_) RAZE_NEON_SAT_MASK_T(fms_sat_)

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(armneon_tag, V x, T y, M mask) noexcept {
    return neon_selectz_raw(div_sat_<ISA, T>(armneon_tag{}, x, y), mask);
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(armneon_tag, V x, T y, M mask, V src) noexcept {
    return neon_select_raw(div_sat_<ISA, T>(armneon_tag{}, x, y), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(armneon_tag, V x, u32 shift, M mask) noexcept {
    return neon_selectz_raw(left_shift_sat_<ISA, T>(armneon_tag{}, x, shift), mask);
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(armneon_tag, V x, u32 shift, M mask, V src) noexcept {
    return neon_select_raw(left_shift_sat_<ISA, T>(armneon_tag{}, x, shift), src, mask);
}

#undef RAZE_NEON_SAT_MASK_B
#undef RAZE_NEON_SAT_MASK_U
#undef RAZE_NEON_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif
#endif
