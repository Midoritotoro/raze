#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Div.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdiv_f32_x(sve_ptrue<u32>(), sve_f32(x), sve_f32(y)));
    else                                  return sve_ret<V>(svdiv_f64_x(sve_ptrue<u64>(), sve_f64(x), sve_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svdiv_n_f32_x(sve_ptrue<u32>(), sve_f32(x), y));
    else                                  return sve_ret<V>(svdiv_n_f64_x(sve_ptrue<u64>(), sve_f64(x), y));
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y) noexcept {
    if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>)
            return sve_ret<V>(svdiv_s32_x(sve_ptrue<u32>(), sve_s32(x), sve_s32(y)));
        else
            return sve_ret<V>(svdiv_u32_x(sve_ptrue<u32>(), sve_u32(x), sve_u32(y)));
    }
    else if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>)
            return sve_ret<V>(svdiv_s64_x(sve_ptrue<u64>(), sve_s64(x), sve_s64(y)));
        else
            return sve_ret<V>(svdiv_u64_x(sve_ptrue<u64>(), sve_u64(x), sve_u64(y)));
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return div_<ISA, T>(armneon_tag{}, x, y);
    }
    else if constexpr (sizeof(T) == 2) {
        if constexpr (std::is_signed_v<T>) {
            const svint32_t q_lo = svdiv_s32_x(sve_ptrue<u32>(), svunpklo_s32(sve_s16(x)), svunpklo_s32(sve_s16(y)));
            const svint32_t q_hi = svdiv_s32_x(sve_ptrue<u32>(), svunpkhi_s32(sve_s16(x)), svunpkhi_s32(sve_s16(y)));
            return sve_ret<V>(svuzp1_s16(svreinterpret_s16_s32(q_lo), svreinterpret_s16_s32(q_hi)));
        }
        else {
            const svuint32_t q_lo = svdiv_u32_x(sve_ptrue<u32>(), svunpklo_u32(sve_u16(x)), svunpklo_u32(sve_u16(y)));
            const svuint32_t q_hi = svdiv_u32_x(sve_ptrue<u32>(), svunpkhi_u32(sve_u16(x)), svunpkhi_u32(sve_u16(y)));
            return sve_ret<V>(svuzp1_u16(svreinterpret_u16_u32(q_lo), svreinterpret_u16_u32(q_hi)));
        }
    }
    else {
        if constexpr (std::is_signed_v<T>) {
            const svint16_t x_lo = svunpklo_s16(sve_s8(x));
            const svint16_t x_hi = svunpkhi_s16(sve_s8(x));
            const svint16_t y_lo = svunpklo_s16(sve_s8(y));
            const svint16_t y_hi = svunpkhi_s16(sve_s8(y));
            const svint32_t q0 = svdiv_s32_x(sve_ptrue<u32>(), svunpklo_s32(x_lo), svunpklo_s32(y_lo));
            const svint32_t q1 = svdiv_s32_x(sve_ptrue<u32>(), svunpkhi_s32(x_lo), svunpkhi_s32(y_lo));
            const svint32_t q2 = svdiv_s32_x(sve_ptrue<u32>(), svunpklo_s32(x_hi), svunpklo_s32(y_hi));
            const svint32_t q3 = svdiv_s32_x(sve_ptrue<u32>(), svunpkhi_s32(x_hi), svunpkhi_s32(y_hi));
            const svint16_t n0 = svuzp1_s16(svreinterpret_s16_s32(q0), svreinterpret_s16_s32(q1));
            const svint16_t n1 = svuzp1_s16(svreinterpret_s16_s32(q2), svreinterpret_s16_s32(q3));
            return sve_ret<V>(svuzp1_s8(svreinterpret_s8_s16(n0), svreinterpret_s8_s16(n1)));
        }
        else {
            const svuint16_t x_lo = svunpklo_u16(sve_u8(x));
            const svuint16_t x_hi = svunpkhi_u16(sve_u8(x));
            const svuint16_t y_lo = svunpklo_u16(sve_u8(y));
            const svuint16_t y_hi = svunpkhi_u16(sve_u8(y));
            const svuint32_t q0 = svdiv_u32_x(sve_ptrue<u32>(), svunpklo_u32(x_lo), svunpklo_u32(y_lo));
            const svuint32_t q1 = svdiv_u32_x(sve_ptrue<u32>(), svunpkhi_u32(x_lo), svunpkhi_u32(y_lo));
            const svuint32_t q2 = svdiv_u32_x(sve_ptrue<u32>(), svunpklo_u32(x_hi), svunpklo_u32(y_hi));
            const svuint32_t q3 = svdiv_u32_x(sve_ptrue<u32>(), svunpkhi_u32(x_hi), svunpkhi_u32(y_hi));
            const svuint16_t n0 = svuzp1_u16(svreinterpret_u16_u32(q0), svreinterpret_u16_u32(q1));
            const svuint16_t n1 = svuzp1_u16(svreinterpret_u16_u32(q2), svreinterpret_u16_u32(q3));
            return sve_ret<V>(svuzp1_u8(svreinterpret_u8_u16(n0), svreinterpret_u8_u16(n1)));
        }
    }
}

template <arch::ISA ISA, std::integral T, sve_intrin_type V>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y) noexcept {
    if constexpr (sizeof(T) == 4) {
        if constexpr (std::is_signed_v<T>)
            return sve_ret<V>(svdiv_n_s32_x(sve_ptrue<u32>(), sve_s32(x), static_cast<int32_t>(y)));
        else
            return sve_ret<V>(svdiv_n_u32_x(sve_ptrue<u32>(), sve_u32(x), static_cast<uint32_t>(y)));
    }
    else if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_signed_v<T>)
            return sve_ret<V>(svdiv_n_s64_x(sve_ptrue<u64>(), sve_s64(x), static_cast<int64_t>(y)));
        else
            return sve_ret<V>(svdiv_n_u64_x(sve_ptrue<u64>(), sve_u64(x), static_cast<uint64_t>(y)));
    }
    else if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return div_<ISA, T>(armneon_tag{}, x, y);
    }
    else if constexpr (sizeof(T) == 2) {
        return div_<ISA, T>(armsve_tag{}, x, sve_ret<V>(svdup_n_u16(static_cast<u16>(y))));
    }
    else {
        return div_<ISA, T>(armsve_tag{}, x, sve_ret<V>(svdup_n_u8(static_cast<u8>(y))));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(div_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y, M mask) noexcept {
    return sve_selectz_raw(div_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V div_(armsve_tag, V x, T y, M mask, V src) noexcept {
    return sve_select_raw<T>(div_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
