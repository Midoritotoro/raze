#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/GreaterEqual.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, V x, V y) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmpge_f32(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y));
    else if constexpr (std::is_same_v<T, f64>) p = svcmpge_f64(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) p = svcmpge_s8(sve_ptrue_for<V, u8>(), sve_s8(x), sve_s8(y));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) p = svcmpge_u8(sve_ptrue_for<V, u8>(), sve_u8(x), sve_u8(y));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) p = svcmpge_s16(sve_ptrue_for<V, u16>(), sve_s16(x), sve_s16(y));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) p = svcmpge_u16(sve_ptrue_for<V, u16>(), sve_u16(x), sve_u16(y));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) p = svcmpge_s32(sve_ptrue_for<V, u32>(), sve_s32(x), sve_s32(y));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) p = svcmpge_u32(sve_ptrue_for<V, u32>(), sve_u32(x), sve_u32(y));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) p = svcmpge_s64(sve_ptrue_for<V, u64>(), sve_s64(x), sve_s64(y));
    else p = svcmpge_u64(sve_ptrue_for<V, u64>(), sve_u64(x), sve_u64(y));
    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, V x, T y) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmpge_n_f32(sve_ptrue_for<V, u32>(), sve_f32(x), y);
    else if constexpr (std::is_same_v<T, f64>) p = svcmpge_n_f64(sve_ptrue_for<V, u64>(), sve_f64(x), y);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) p = svcmpge_n_s8(sve_ptrue_for<V, u8>(), sve_s8(x), static_cast<std::int8_t>(y));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) p = svcmpge_n_u8(sve_ptrue_for<V, u8>(), sve_u8(x), static_cast<std::uint8_t>(y));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) p = svcmpge_n_s16(sve_ptrue_for<V, u16>(), sve_s16(x), static_cast<std::int16_t>(y));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) p = svcmpge_n_u16(sve_ptrue_for<V, u16>(), sve_u16(x), static_cast<std::uint16_t>(y));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) p = svcmpge_n_s32(sve_ptrue_for<V, u32>(), sve_s32(x), static_cast<std::int32_t>(y));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) p = svcmpge_n_u32(sve_ptrue_for<V, u32>(), sve_u32(x), static_cast<std::uint32_t>(y));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) p = svcmpge_n_s64(sve_ptrue_for<V, u64>(), sve_s64(x), static_cast<std::int64_t>(y));
    else p = svcmpge_n_u64(sve_ptrue_for<V, u64>(), sve_u64(x), static_cast<std::uint64_t>(y));
    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, T x, V y) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmple_n_f32(sve_ptrue_for<V, u32>(), sve_f32(y), x);
    else if constexpr (std::is_same_v<T, f64>) p = svcmple_n_f64(sve_ptrue_for<V, u64>(), sve_f64(y), x);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) p = svcmple_n_s8(sve_ptrue_for<V, u8>(), sve_s8(y), static_cast<std::int8_t>(x));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) p = svcmple_n_u8(sve_ptrue_for<V, u8>(), sve_u8(y), static_cast<std::uint8_t>(x));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) p = svcmple_n_s16(sve_ptrue_for<V, u16>(), sve_s16(y), static_cast<std::int16_t>(x));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) p = svcmple_n_u16(sve_ptrue_for<V, u16>(), sve_u16(y), static_cast<std::uint16_t>(x));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) p = svcmple_n_s32(sve_ptrue_for<V, u32>(), sve_s32(y), static_cast<std::int32_t>(x));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) p = svcmple_n_u32(sve_ptrue_for<V, u32>(), sve_u32(y), static_cast<std::uint32_t>(x));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) p = svcmple_n_s64(sve_ptrue_for<V, u64>(), sve_s64(y), static_cast<std::int64_t>(x));
    else p = svcmple_n_u64(sve_ptrue_for<V, u64>(), sve_u64(y), static_cast<std::uint64_t>(x));
    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_mask_and<T>(greater_equal_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_mask_and<T>(greater_equal_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> greater_equal_(armsve_tag, T x, V y, M mask) noexcept {
    return sve_mask_and<T>(greater_equal_<ISA, T>(armsve_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
