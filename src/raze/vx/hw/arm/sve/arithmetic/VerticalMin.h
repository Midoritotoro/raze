#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_VERTICALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_VERTICALMIN_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMin.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svminnm_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svminnm_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return sve_ret<V>(svmin_s8_x(sve_ptrue_for<V, u8>(), sve_s8(x), sve_s8(y)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_u8_x(sve_ptrue_for<V, u8>(), sve_u8(x), sve_u8(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return sve_ret<V>(svmin_s16_x(sve_ptrue_for<V, u16>(), sve_s16(x), sve_s16(y)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_u16_x(sve_ptrue_for<V, u16>(), sve_u16(x), sve_u16(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return sve_ret<V>(svmin_s32_x(sve_ptrue_for<V, u32>(), sve_s32(x), sve_s32(y)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), sve_u32(y)));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) return sve_ret<V>(svmin_s64_x(sve_ptrue_for<V, u64>(), sve_s64(x), sve_s64(y)));
    else return sve_ret<V>(svmin_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), sve_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svminnm_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), y));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svminnm_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), y));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return sve_ret<V>(svmin_n_s8_x(sve_ptrue_for<V, u8>(), sve_s8(x), static_cast<std::int8_t>(y)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_n_u8_x(sve_ptrue_for<V, u8>(), sve_u8(x), static_cast<std::uint8_t>(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return sve_ret<V>(svmin_n_s16_x(sve_ptrue_for<V, u16>(), sve_s16(x), static_cast<std::int16_t>(y)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_n_u16_x(sve_ptrue_for<V, u16>(), sve_u16(x), static_cast<std::uint16_t>(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return sve_ret<V>(svmin_n_s32_x(sve_ptrue_for<V, u32>(), sve_s32(x), static_cast<std::int32_t>(y)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return sve_ret<V>(svmin_n_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), static_cast<std::uint32_t>(y)));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) return sve_ret<V>(svmin_n_s64_x(sve_ptrue_for<V, u64>(), sve_s64(x), static_cast<std::int64_t>(y)));
    else return sve_ret<V>(svmin_n_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), static_cast<std::uint64_t>(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, T x, V y) noexcept {
    return vertical_min_<ISA, T>(armsve_tag{}, y, x);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw<T>(vertical_min_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_selectz_raw<T>(vertical_min_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, T x, V y, M mask) noexcept {
    return vertical_min_<ISA, T>(armsve_tag{}, y, x, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(vertical_min_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, V x, T y, M mask, V src) noexcept {
    return sve_select_raw<T>(vertical_min_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(armsve_tag, T x, V y, M mask, V src) noexcept {
    return vertical_min_<ISA, T>(armsve_tag{}, y, x, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
