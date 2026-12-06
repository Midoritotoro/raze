#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

#define RAZE_NEON_CMP_MASK_WRAPPER(NAME)                                                                     \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
raze_nodiscard raze_always_inline auto NAME(armneon_tag, V x, V y, M mask) noexcept {                        \
    return neon_mask_and(NAME<ISA, T>(armneon_tag{}, x, y), mask);                                           \
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> equal_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vceqq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vceqq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1)         return as<R>(vceqq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<R>(vceqq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4)         return as<R>(vceqq_u32(neon_u32(x), neon_u32(y)));
    else                                       return as<R>(vceqq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> not_equal_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    return as<R>(vmvnq_u8(neon_u8(equal_<ISA, T>(armneon_tag{}, x, y))));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> less_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vcltq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vcltq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<R>(vcltq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<R>(vcltq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<R>(vcltq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<R>(vcltq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<R>(vcltq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<R>(vcltq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) return as<R>(vcltq_s64(neon_s64(x), neon_s64(y)));
    else                                       return as<R>(vcltq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> less_equal_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vcleq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vcleq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<R>(vcleq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<R>(vcleq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<R>(vcleq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<R>(vcleq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<R>(vcleq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<R>(vcleq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) return as<R>(vcleq_s64(neon_s64(x), neon_s64(y)));
    else                                       return as<R>(vcleq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> greater_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vcgtq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vcgtq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<R>(vcgtq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<R>(vcgtq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<R>(vcgtq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<R>(vcgtq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<R>(vcgtq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<R>(vcgtq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) return as<R>(vcgtq_s64(neon_s64(x), neon_s64(y)));
    else                                       return as<R>(vcgtq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> greater_equal_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vcgeq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vcgeq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<R>(vcgeq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<R>(vcgeq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<R>(vcgeq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<R>(vcgeq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<R>(vcgeq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<R>(vcgeq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) return as<R>(vcgeq_s64(neon_s64(x), neon_s64(y)));
    else                                       return as<R>(vcgeq_u64(neon_u64(x), neon_u64(y)));
}

RAZE_NEON_CMP_MASK_WRAPPER(equal_)
RAZE_NEON_CMP_MASK_WRAPPER(not_equal_)
RAZE_NEON_CMP_MASK_WRAPPER(less_)
RAZE_NEON_CMP_MASK_WRAPPER(less_equal_)
RAZE_NEON_CMP_MASK_WRAPPER(greater_)
RAZE_NEON_CMP_MASK_WRAPPER(greater_equal_)

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_nan_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) return as<R>(vmvnq_u32(vceqq_f32(neon_f32(x), neon_f32(x))));
    else                                  return as<R>(vmvnq_u8(as<uint8x16_t>(vceqq_f64(neon_f64(x), neon_f64(x)))));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_inf_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)
        return as<R>(vceqq_u32(vshlq_n_u32(neon_u32(x), 1), vdupq_n_u32(0xFF000000u)));
    else
        return as<R>(vceqq_u64(vshlq_n_u64(neon_u64(x), 1), vdupq_n_u64(0xFFE0000000000000ull)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_finite_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)
        return as<R>(vcltq_u32(vshlq_n_u32(neon_u32(x), 1), vdupq_n_u32(0xFF000000u)));
    else
        return as<R>(vcltq_u64(vshlq_n_u64(neon_u64(x), 1), vdupq_n_u64(0xFFE0000000000000ull)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_not_finite_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)
        return as<R>(vcgeq_u32(vshlq_n_u32(neon_u32(x), 1), vdupq_n_u32(0xFF000000u)));
    else
        return as<R>(vcgeq_u64(vshlq_n_u64(neon_u64(x), 1), vdupq_n_u64(0xFFE0000000000000ull)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_zero_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) return as<R>(vceqzq_f32(neon_f32(x)));
    else                                  return as<R>(vceqzq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> signbit_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) return as<R>(vcltzq_s32(neon_s32(x)));
    else                                  return as<R>(vcltzq_s64(neon_s64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_normal_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto shifted = vshlq_n_u32(neon_u32(x), 1);
        return as<R>(vcgeq_u32(vaddq_u32(shifted, vdupq_n_u32(0x01000000u)), vdupq_n_u32(0x02000000u)));
    }
    else {
        const auto shifted = vshlq_n_u64(neon_u64(x), 1);
        return as<R>(vcgeq_u64(vaddq_u64(shifted, vdupq_n_u64(0x0020000000000000ull)),
            vdupq_n_u64(0x0040000000000000ull)));
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_subnormal_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto shifted = vshlq_n_u32(neon_u32(x), 1);
        return as<R>(vbicq_u32(vcltq_u32(shifted, vdupq_n_u32(0x01000000u)), vceqzq_u32(shifted)));
    }
    else {
        const auto shifted = vshlq_n_u64(neon_u64(x), 1);
        return as<R>(vbicq_u64(vcltq_u64(shifted, vdupq_n_u64(0x0020000000000000ull)), vceqzq_u64(shifted)));
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_unordered_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto ord = vandq_u32(vceqq_f32(neon_f32(x), neon_f32(x)), vceqq_f32(neon_f32(y), neon_f32(y)));
        return as<R>(vmvnq_u32(ord));
    }
    else {
        const auto ord = vandq_u64(vceqq_f64(neon_f64(x), neon_f64(x)), vceqq_f64(neon_f64(y), neon_f64(y)));
        return as<R>(vmvnq_u8(as<uint8x16_t>(ord)));
    }
}

#define RAZE_NEON_UNARY_FP_CMP_MASK(NAME)                                                                    \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                        \
raze_nodiscard raze_always_inline auto NAME(armneon_tag, V x, M mask) noexcept {                             \
    return neon_mask_and(NAME<ISA, T>(armneon_tag{}, x), mask);                                              \
}

RAZE_NEON_UNARY_FP_CMP_MASK(is_nan_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_inf_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_finite_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_not_finite_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_normal_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_subnormal_)
RAZE_NEON_UNARY_FP_CMP_MASK(is_zero_)
RAZE_NEON_UNARY_FP_CMP_MASK(signbit_)

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline auto is_unordered_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_mask_and(is_unordered_<ISA, T>(armneon_tag{}, x, y), mask);
}

#undef RAZE_NEON_CMP_MASK_WRAPPER
#undef RAZE_NEON_UNARY_FP_CMP_MASK

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif