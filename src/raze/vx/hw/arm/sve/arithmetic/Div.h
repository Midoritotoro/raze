#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Div.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdiv_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), sve_f32(y)));
    else return sve_ret<V>(svdiv_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), sve_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdiv_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(x), y));
    else return sve_ret<V>(svdiv_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(x), y));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, T x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdivr_n_f32_x(sve_ptrue_for<V, u32>(), sve_f32(y), x));
    else return sve_ret<V>(svdivr_n_f64_x(sve_ptrue_for<V, u64>(), sve_f64(y), x));
}

template <arch::ISA ISA, std::integral T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y) noexcept {
    if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdiv_s32_x(sve_ptrue_for<V, u32>(), sve_s32(x), sve_s32(y)));
        else return sve_ret<V>(svdiv_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), sve_u32(y)));
    }
    else if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdiv_s64_x(sve_ptrue_for<V, u64>(), sve_s64(x), sve_s64(y)));
        else return sve_ret<V>(svdiv_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), sve_u64(y)));
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN && !sve_sizeless_type<V>) {
        return div_<ISA, T>(armneon_tag{}, x, y);
    }
    else if constexpr (sizeof(T) == 2) {
        const svbool_t pg32 = sve_ptrue_for<V, u32>();
        if constexpr (std::is_signed_v<T>) {
            const auto q_lo = svdiv_s32_x(pg32, svunpklo_s32(sve_s16(x)), svunpklo_s32(sve_s16(y)));
            const auto q_hi = svdiv_s32_x(pg32, svunpkhi_s32(sve_s16(x)), svunpkhi_s32(sve_s16(y)));
            return sve_ret<V>(svuzp1_s16(svreinterpret_s16_s32(q_lo), svreinterpret_s16_s32(q_hi)));
        }
        else {
            const auto q_lo = svdiv_u32_x(pg32, svunpklo_u32(sve_u16(x)), svunpklo_u32(sve_u16(y)));
            const auto q_hi = svdiv_u32_x(pg32, svunpkhi_u32(sve_u16(x)), svunpkhi_u32(sve_u16(y)));
            return sve_ret<V>(svuzp1_u16(svreinterpret_u16_u32(q_lo), svreinterpret_u16_u32(q_hi)));
        }
    }
    else {
        const svbool_t pg32 = sve_ptrue_for<V, u32>();
        if constexpr (std::is_signed_v<T>) {
            const auto q0 = svdiv_s32_x(pg32, svunpklo_s32(svunpklo_s16(sve_s8(x))), svunpklo_s32(svunpklo_s16(sve_s8(y))));
            const auto q1 = svdiv_s32_x(pg32, svunpkhi_s32(svunpklo_s16(sve_s8(x))), svunpkhi_s32(svunpklo_s16(sve_s8(y))));
            const auto q2 = svdiv_s32_x(pg32, svunpklo_s32(svunpkhi_s16(sve_s8(x))), svunpklo_s32(svunpkhi_s16(sve_s8(y))));
            const auto q3 = svdiv_s32_x(pg32, svunpkhi_s32(svunpkhi_s16(sve_s8(x))), svunpkhi_s32(svunpkhi_s16(sve_s8(y))));
            const auto n0 = svuzp1_s16(svreinterpret_s16_s32(q0), svreinterpret_s16_s32(q1));
            const auto n1 = svuzp1_s16(svreinterpret_s16_s32(q2), svreinterpret_s16_s32(q3));
            return sve_ret<V>(svuzp1_s8(svreinterpret_s8_s16(n0), svreinterpret_s8_s16(n1)));
        }
        else {
            const auto q0 = svdiv_u32_x(pg32, svunpklo_u32(svunpklo_u16(sve_u8(x))), svunpklo_u32(svunpklo_u16(sve_u8(y))));
            const auto q1 = svdiv_u32_x(pg32, svunpkhi_u32(svunpklo_u16(sve_u8(x))), svunpkhi_u32(svunpklo_u16(sve_u8(y))));
            const auto q2 = svdiv_u32_x(pg32, svunpklo_u32(svunpkhi_u16(sve_u8(x))), svunpklo_u32(svunpkhi_u16(sve_u8(y))));
            const auto q3 = svdiv_u32_x(pg32, svunpkhi_u32(svunpkhi_u16(sve_u8(x))), svunpkhi_u32(svunpkhi_u16(sve_u8(y))));
            const auto n0 = svuzp1_u16(svreinterpret_u16_u32(q0), svreinterpret_u16_u32(q1));
            const auto n1 = svuzp1_u16(svreinterpret_u16_u32(q2), svreinterpret_u16_u32(q3));
            return sve_ret<V>(svuzp1_u8(svreinterpret_u8_u16(n0), svreinterpret_u8_u16(n1)));
        }
    }
}

template <arch::ISA ISA, std::integral T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdiv_n_s32_x(sve_ptrue_for<V, u32>(), sve_s32(x), static_cast<std::int32_t>(y)));
        else return sve_ret<V>(svdiv_n_u32_x(sve_ptrue_for<V, u32>(), sve_u32(x), static_cast<std::uint32_t>(y)));
    }
    else if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdiv_n_s64_x(sve_ptrue_for<V, u64>(), sve_s64(x), static_cast<std::int64_t>(y)));
        else return sve_ret<V>(svdiv_n_u64_x(sve_ptrue_for<V, u64>(), sve_u64(x), static_cast<std::uint64_t>(y)));
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN && !sve_sizeless_type<V>) return div_<ISA, T>(armneon_tag{}, x, y);
    else if constexpr (sizeof(T) == 2) return div_<ISA, T>(armsve_tag{}, x, sve_ret<V>(svdup_n_u16(static_cast<std::uint16_t>(y))));
    else return div_<ISA, T>(armsve_tag{}, x, sve_ret<V>(svdup_n_u8(static_cast<std::uint8_t>(y))));
}

template <arch::ISA ISA, std::integral T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, T x, V y) noexcept {
    if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdivr_n_s32_x(sve_ptrue_for<V, u32>(), sve_s32(y), static_cast<std::int32_t>(x)));
        else return sve_ret<V>(svdivr_n_u32_x(sve_ptrue_for<V, u32>(), sve_u32(y), static_cast<std::uint32_t>(x)));
    }
    else if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>) return sve_ret<V>(svdivr_n_s64_x(sve_ptrue_for<V, u64>(), sve_s64(y), static_cast<std::int64_t>(x)));
        else return sve_ret<V>(svdivr_n_u64_x(sve_ptrue_for<V, u64>(), sve_u64(y), static_cast<std::uint64_t>(x)));
    }
    else if constexpr (sizeof(T) == 2) return div_<ISA, T>(armsve_tag{}, sve_ret<V>(svdup_n_u16(static_cast<std::uint16_t>(x))), y);
    else return div_<ISA, T>(armsve_tag{}, sve_ret<V>(svdup_n_u8(static_cast<std::uint8_t>(x))), y);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_selectz_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y, M mask, V src) noexcept {
    return sve_select_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, T x, V y, M mask) noexcept {
    return sve_selectz_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, T x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
