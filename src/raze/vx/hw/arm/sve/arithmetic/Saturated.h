#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Saturated.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V add_sat_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svadd_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svadd_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqadd_s8(sve_s8(x), sve_s8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqadd_s16(sve_s16(x), sve_s16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqadd_s32(sve_s32(x), sve_s32(y)));
        else return sve_ret<V>(svqadd_s64(sve_s64(x), sve_s64(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqadd_u8(sve_u8(x), sve_u8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqadd_u16(sve_u16(x), sve_u16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqadd_u32(sve_u32(x), sve_u32(y)));
        else return sve_ret<V>(svqadd_u64(sve_u64(x), sve_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V add_sat_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svadd_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), y));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svadd_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), y));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqadd_n_s8(sve_s8(x), static_cast<std::int8_t>(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqadd_n_s16(sve_s16(x), static_cast<std::int16_t>(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqadd_n_s32(sve_s32(x), static_cast<std::int32_t>(y)));
        else return sve_ret<V>(svqadd_n_s64(sve_s64(x), static_cast<std::int64_t>(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqadd_n_u8(sve_u8(x), static_cast<std::uint8_t>(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqadd_n_u16(sve_u16(x), static_cast<std::uint16_t>(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqadd_n_u32(sve_u32(x), static_cast<std::uint32_t>(y)));
        else return sve_ret<V>(svqadd_n_u64(sve_u64(x), static_cast<std::uint64_t>(y)));
    }
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V add_sat_(armsve_tag, T x, V y) noexcept { return add_sat_<ISA, T>(armsve_tag{}, y, x); }

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sub_sat_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svsub_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svsub_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_s8(sve_s8(x), sve_s8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_s16(sve_s16(x), sve_s16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_s32(sve_s32(x), sve_s32(y)));
        else return sve_ret<V>(svqsub_s64(sve_s64(x), sve_s64(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_u8(sve_u8(x), sve_u8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_u16(sve_u16(x), sve_u16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_u32(sve_u32(x), sve_u32(y)));
        else return sve_ret<V>(svqsub_u64(sve_u64(x), sve_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sub_sat_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svsub_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), y));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svsub_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), y));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_n_s8(sve_s8(x), static_cast<std::int8_t>(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_n_s16(sve_s16(x), static_cast<std::int16_t>(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_n_s32(sve_s32(x), static_cast<std::int32_t>(y)));
        else return sve_ret<V>(svqsub_n_s64(sve_s64(x), static_cast<std::int64_t>(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_n_u8(sve_u8(x), static_cast<std::uint8_t>(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_n_u16(sve_u16(x), static_cast<std::uint16_t>(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_n_u32(sve_u32(x), static_cast<std::uint32_t>(y)));
        else return sve_ret<V>(svqsub_n_u64(sve_u64(x), static_cast<std::uint64_t>(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sub_sat_(armsve_tag, T x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svsubr_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(y), x));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svsubr_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(y), x));
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_s8(svdup_n_s8(static_cast<std::int8_t>(x)), sve_s8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_s16(svdup_n_s16(static_cast<std::int16_t>(x)), sve_s16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_s32(svdup_n_s32(static_cast<std::int32_t>(x)), sve_s32(y)));
        else return sve_ret<V>(svqsub_s64(svdup_n_s64(static_cast<std::int64_t>(x)), sve_s64(y)));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_u8(svdup_n_u8(static_cast<std::uint8_t>(x)), sve_u8(y)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_u16(svdup_n_u16(static_cast<std::uint16_t>(x)), sve_u16(y)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_u32(svdup_n_u32(static_cast<std::uint32_t>(x)), sve_u32(y)));
        else return sve_ret<V>(svqsub_u64(svdup_n_u64(static_cast<std::uint64_t>(x)), sve_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V negate_sat_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svneg_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svneg_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x)));
    else if constexpr (std::is_unsigned_v<T>) {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svdup_n_u8(0));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svdup_n_u16(0));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svdup_n_u32(0));
        else return sve_ret<V>(svdup_n_u64(0));
    }
    else {
        if constexpr (sizeof(T) == 1) return sve_ret<V>(svqsub_s8(svdup_n_s8(0), sve_s8(x)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svqsub_s16(svdup_n_s16(0), sve_s16(x)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svqsub_s32(svdup_n_s32(0), sve_s32(x)));
        else return sve_ret<V>(svqsub_s64(svdup_n_s64(0), sve_s64(x)));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V abs_sat_(armsve_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>) return x;
    else if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svabs_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svabs_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x)));
    else if constexpr (sizeof(T) == 1) return sve_ret<V>(svmax_s8_x(sve_ptrue_for<V, u8>(), sve_s8(x), svqsub_s8(svdup_n_s8(0), sve_s8(x))));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svmax_s16_x(sve_ptrue_for<V, u16>(), sve_s16(x), svqsub_s16(svdup_n_s16(0), sve_s16(x))));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svmax_s32_x(sve_ptrue_for<V, u32>(), sve_s32(x), svqsub_s32(svdup_n_s32(0), sve_s32(x))));
    else return sve_ret<V>(svmax_s64_x(sve_ptrue_for<V, u64>(), sve_s64(x), svqsub_s64(svdup_n_s64(0), sve_s64(x))));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V mul_sat_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svmul_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svmul_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
    else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V mul_sat_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svmul_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), y));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svmul_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), y));
    else return mul_sat_<ISA, T>(armsve_tag{}, x, broadcast_<ISA, V>(armsve_tag{}, y));
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V mul_sat_(armsve_tag, T x, V y) noexcept { return mul_sat_<ISA, T>(armsve_tag{}, y, x); }

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_sat_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdiv_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svdiv_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
    else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, b); });
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_sat_(armsve_tag, V x, T y) noexcept {
    return div_sat_<ISA, T>(armsve_tag{}, x, broadcast_<ISA, V>(armsve_tag{}, y));
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V fma_sat_(armsve_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svmla_f32_x(sve_ptrue_for<V, u32>(), sve_f32(z), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svmla_f64_x(sve_ptrue_for<V, u64>(), sve_f64(z), sve_f64(x), sve_f64(y)));
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fma_sat(a, b, c); });
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V fms_sat_(armsve_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svmla_f32_x(sve_ptrue_for<V, u32>(), svneg_f32_x(sve_ptrue_for<V, u32>(), sve_f32(z)), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svmla_f64_x(sve_ptrue_for<V, u64>(), svneg_f64_x(sve_ptrue_for<V, u64>(), sve_f64(z)), sve_f64(x), sve_f64(y)));
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fms_sat(a, b, c); });
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(armsve_tag, V x, u32 shift) noexcept {
    if constexpr (std::floating_point<T>) return left_shift_sat_<ISA, T>(cpu_tag{}, x, shift);
    else {
        if (shift == 0) return x;
        constexpr u32 W = sizeof(T) * 8;
        const auto pg = sve_ptrue_for<V, T>();
        if constexpr (std::is_unsigned_v<T>) {
            if constexpr (sizeof(T) == 1) {
                const auto vx = sve_u8(x);
                const auto mx = svdup_n_u8(std::numeric_limits<T>::max());
                if (shift >= W) return sve_ret<V>(svsel_u8(svcmpeq_n_u8(pg, vx, 0), svdup_n_u8(0), mx));
                return sve_ret<V>(svsel_u8(svcmpgt_n_u8(pg, vx, static_cast<u8>(std::numeric_limits<T>::max() >> shift)), mx, svlsl_n_u8_x(pg, vx, shift)));
            }
            else if constexpr (sizeof(T) == 2) {
                const auto vx = sve_u16(x);
                const auto mx = svdup_n_u16(std::numeric_limits<T>::max());
                if (shift >= W) return sve_ret<V>(svsel_u16(svcmpeq_n_u16(pg, vx, 0), svdup_n_u16(0), mx));
                return sve_ret<V>(svsel_u16(svcmpgt_n_u16(pg, vx, static_cast<u16>(std::numeric_limits<T>::max() >> shift)), mx, svlsl_n_u16_x(pg, vx, shift)));
            }
            else if constexpr (sizeof(T) == 4) {
                const auto vx = sve_u32(x);
                const auto mx = svdup_n_u32(std::numeric_limits<T>::max());
                if (shift >= W) return sve_ret<V>(svsel_u32(svcmpeq_n_u32(pg, vx, 0), svdup_n_u32(0), mx));
                return sve_ret<V>(svsel_u32(svcmpgt_n_u32(pg, vx, static_cast<u32>(std::numeric_limits<T>::max() >> shift)), mx, svlsl_n_u32_x(pg, vx, shift)));
            }
            else {
                const auto vx = sve_u64(x);
                const auto mx = svdup_n_u64(std::numeric_limits<T>::max());
                if (shift >= W) return sve_ret<V>(svsel_u64(svcmpeq_n_u64(pg, vx, 0), svdup_n_u64(0), mx));
                return sve_ret<V>(svsel_u64(svcmpgt_n_u64(pg, vx, static_cast<u64>(std::numeric_limits<T>::max() >> shift)), mx, svlsl_n_u64_x(pg, vx, shift)));
            }
        }
        else {
            const T hi = std::numeric_limits<T>::max();
            const T lo = std::numeric_limits<T>::min();
            if constexpr (sizeof(T) == 1) {
                const auto vx = sve_s8(x);
                if (shift >= W) return sve_ret<V>(svsel_s8(svcmpgt_n_s8(pg, vx, 0), svdup_n_s8(hi), svsel_s8(svcmplt_n_s8(pg, vx, 0), svdup_n_s8(lo), svdup_n_s8(0))));
                const T mi = static_cast<T>(hi >> shift), ni = static_cast<T>(-mi - T(1));
                auto r = svlsl_n_s8_x(pg, vx, shift);
                r = svsel_s8(svcmpgt_n_s8(pg, vx, mi), svdup_n_s8(hi), r);
                return sve_ret<V>(svsel_s8(svcmplt_n_s8(pg, vx, ni), svdup_n_s8(lo), r));
            }
            else if constexpr (sizeof(T) == 2) {
                const auto vx = sve_s16(x);
                if (shift >= W) return sve_ret<V>(svsel_s16(svcmpgt_n_s16(pg, vx, 0), svdup_n_s16(hi), svsel_s16(svcmplt_n_s16(pg, vx, 0), svdup_n_s16(lo), svdup_n_s16(0))));
                const T mi = static_cast<T>(hi >> shift), ni = static_cast<T>(-mi - T(1));
                auto r = svlsl_n_s16_x(pg, vx, shift);
                r = svsel_s16(svcmpgt_n_s16(pg, vx, mi), svdup_n_s16(hi), r);
                return sve_ret<V>(svsel_s16(svcmplt_n_s16(pg, vx, ni), svdup_n_s16(lo), r));
            }
            else if constexpr (sizeof(T) == 4) {
                const auto vx = sve_s32(x);
                if (shift >= W) return sve_ret<V>(svsel_s32(svcmpgt_n_s32(pg, vx, 0), svdup_n_s32(hi), svsel_s32(svcmplt_n_s32(pg, vx, 0), svdup_n_s32(lo), svdup_n_s32(0))));
                const T mi = static_cast<T>(hi >> shift), ni = static_cast<T>(-mi - T(1));
                auto r = svlsl_n_s32_x(pg, vx, shift);
                r = svsel_s32(svcmpgt_n_s32(pg, vx, mi), svdup_n_s32(hi), r);
                return sve_ret<V>(svsel_s32(svcmplt_n_s32(pg, vx, ni), svdup_n_s32(lo), r));
            }
            else {
                const auto vx = sve_s64(x);
                if (shift >= W) return sve_ret<V>(svsel_s64(svcmpgt_n_s64(pg, vx, 0), svdup_n_s64(hi), svsel_s64(svcmplt_n_s64(pg, vx, 0), svdup_n_s64(lo), svdup_n_s64(0))));
                const T mi = static_cast<T>(hi >> shift), ni = static_cast<T>(-mi - T(1));
                auto r = svlsl_n_s64_x(pg, vx, shift);
                r = svsel_s64(svcmpgt_n_s64(pg, vx, mi), svdup_n_s64(hi), r);
                return sve_ret<V>(svsel_s64(svcmplt_n_s64(pg, vx, ni), svdup_n_s64(lo), r));
            }
        }
    }
}

#define RAZE_SVE_SAT_MASK_B(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, M mask) noexcept {                             \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), mask);                                        \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, M mask, V src) noexcept {                      \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), src, mask);                                    \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, T y, M mask) noexcept {                             \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), mask);                                        \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, T y, M mask, V src) noexcept {                      \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), src, mask);                                    \
}

RAZE_SVE_SAT_MASK_B(add_sat_) RAZE_SVE_SAT_MASK_B(sub_sat_) RAZE_SVE_SAT_MASK_B(mul_sat_) RAZE_SVE_SAT_MASK_B(div_sat_)

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V add_sat_(armsve_tag, T x, V y, M mask) noexcept { return add_sat_<ISA, T>(armsve_tag{}, y, x, mask); }
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V add_sat_(armsve_tag, T x, V y, M mask, V src) noexcept { return add_sat_<ISA, T>(armsve_tag{}, y, x, mask, src); }
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V sub_sat_(armsve_tag, T x, V y, M mask) noexcept { return sve_selectz_raw<T>(sub_sat_<ISA, T>(armsve_tag{}, x, y), mask); }
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V sub_sat_(armsve_tag, T x, V y, M mask, V src) noexcept { return sve_select_raw<T>(sub_sat_<ISA, T>(armsve_tag{}, x, y), src, mask); }
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V mul_sat_(armsve_tag, T x, V y, M mask) noexcept { return mul_sat_<ISA, T>(armsve_tag{}, y, x, mask); }
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V mul_sat_(armsve_tag, T x, V y, M mask, V src) noexcept { return mul_sat_<ISA, T>(armsve_tag{}, y, x, mask, src); }

#define RAZE_SVE_SAT_MASK_U(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, M mask) noexcept {                                  \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x), mask);                                           \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, M mask, V src) noexcept {                           \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x), src, mask);                                       \
}
#define RAZE_SVE_SAT_MASK_T(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, V z, M mask) noexcept {                        \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y, z), mask);                                     \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, V z, M mask, V src) noexcept {                 \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y, z), src, mask);                                 \
}

RAZE_SVE_SAT_MASK_U(negate_sat_) RAZE_SVE_SAT_MASK_U(abs_sat_)
RAZE_SVE_SAT_MASK_T(fma_sat_) RAZE_SVE_SAT_MASK_T(fms_sat_)

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(armsve_tag, V x, u32 shift, M mask) noexcept {
    return sve_selectz_raw<T>(left_shift_sat_<ISA, T>(armsve_tag{}, x, shift), mask);
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(armsve_tag, V x, u32 shift, M mask, V src) noexcept {
    return sve_select_raw<T>(left_shift_sat_<ISA, T>(armsve_tag{}, x, shift), src, mask);
}

#undef RAZE_SVE_SAT_MASK_B
#undef RAZE_SVE_SAT_MASK_U
#undef RAZE_SVE_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif
#endif
