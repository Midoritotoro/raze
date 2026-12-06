#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V add_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vaddq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vaddq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vaddq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vaddq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vaddq_u32(neon_u32(x), neon_u32(y)));
    else                                       return as<V>(vaddq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V sub_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vsubq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vsubq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vsubq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vsubq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vsubq_u32(neon_u32(x), neon_u32(y)));
    else                                       return as<V>(vsubq_u64(neon_u64(x), neon_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V mul_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vmulq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vmulq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vmulq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vmulq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vmulq_u32(neon_u32(x), neon_u32(y)));
    else {
        const auto ax = neon_u64(x);
        const auto ay = neon_u64(y);
        const uint32x2_t xlo = vmovn_u64(ax);
        const uint32x2_t ylo = vmovn_u64(ay);
        const uint32x2_t xhi = vshrn_n_u64(ax, 32);
        const uint32x2_t yhi = vshrn_n_u64(ay, 32);
        const uint32x2_t hi  = vmla_u32(vmul_u32(xlo, yhi), xhi, ylo);
        return as<V>(vaddq_u64(vmull_u32(xlo, ylo), vshlq_n_u64(vmovl_u32(hi), 32)));
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vdivq_f64(neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vdivq_f32(neon_f32(x), vdupq_n_f32(y)));
    else                                  return as<V>(vdivq_f64(neon_f64(x), vdupq_n_f64(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V negate_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vnegq_f32(neon_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vnegq_f64(neon_f64(x)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vnegq_s8(neon_s8(x)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vnegq_s16(neon_s16(x)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vnegq_s32(neon_s32(x)));
    else                                       return as<V>(vnegq_s64(neon_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V abs_(armneon_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>)       return x;
    else if constexpr (std::is_same_v<T, f32>) return as<V>(vabsq_f32(neon_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vabsq_f64(neon_f64(x)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vabsq_s8(neon_s8(x)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vabsq_s16(neon_s16(x)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vabsq_s32(neon_s32(x)));
    else                                       return as<V>(vabsq_s64(neon_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V vertical_min_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vminnmq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vminnmq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<V>(vminq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<V>(vminq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<V>(vminq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<V>(vminq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<V>(vminq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<V>(vminq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) {
        const auto m = vcltq_s64(neon_s64(x), neon_s64(y));
        return as<V>(vbslq_s64(m, neon_s64(x), neon_s64(y)));
    }
    else {
        const auto m = vcltq_u64(neon_u64(x), neon_u64(y));
        return as<V>(vbslq_u64(m, neon_u64(x), neon_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V vertical_max_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vmaxnmq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vmaxnmq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (std::is_same_v<T, i8>)  return as<V>(vmaxq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (std::is_same_v<T, u8>)  return as<V>(vmaxq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (std::is_same_v<T, i16>) return as<V>(vmaxq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (std::is_same_v<T, u16>) return as<V>(vmaxq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (std::is_same_v<T, i32>) return as<V>(vmaxq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (std::is_same_v<T, u32>) return as<V>(vmaxq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (std::is_same_v<T, i64>) {
        const auto m = vcgtq_s64(neon_s64(x), neon_s64(y));
        return as<V>(vbslq_s64(m, neon_s64(x), neon_s64(y)));
    }
    else {
        const auto m = vcgtq_u64(neon_u64(x), neon_u64(y));
        return as<V>(vbslq_u64(m, neon_u64(x), neon_u64(y)));
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fma_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmaq_f32(neon_f32(z), neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vfmaq_f64(neon_f64(z), neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fms_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmaq_f32(vnegq_f32(neon_f32(z)), neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vfmaq_f64(vnegq_f64(neon_f64(z)), neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fnma_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmsq_f32(neon_f32(z), neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vfmsq_f64(neon_f64(z), neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fnms_(armneon_tag, V x, V y, V z) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vfmsq_f32(vnegq_f32(neon_f32(z)), neon_f32(x), neon_f32(y)));
    else                                  return as<V>(vfmsq_f64(vnegq_f64(neon_f64(z)), neon_f64(x), neon_f64(y)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V sqrt_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vsqrtq_f32(neon_f32(x)));
    else                                  return as<V>(vsqrtq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = neon_f32(x);
        if constexpr (Raw) {
            const auto e = vrecpeq_f32(a);
            return as<V>(vmulq_f32(e, vrecpsq_f32(a, e)));
        }
        else {
            return as<V>(vdivq_f32(vdupq_n_f32(1.0f), a));
        }
    }
    else {
        const auto a = neon_f64(x);
        if constexpr (Raw) {
            const auto e = vrecpeq_f64(a);
            return as<V>(vmulq_f64(e, vrecpsq_f64(a, e)));
        }
        else {
            return as<V>(vdivq_f64(vdupq_n_f64(1.0), a));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V>
raze_nodiscard raze_always_inline V rsqrt_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto a = neon_f32(x);
        if constexpr (Raw) {
            const auto e = vrsqrteq_f32(a);
            return as<V>(vmulq_f32(e, vrsqrtsq_f32(vmulq_f32(e, e), a)));
        }
        else {
            return as<V>(vdivq_f32(vdupq_n_f32(1.0f), vsqrtq_f32(a)));
        }
    }
    else {
        const auto a = neon_f64(x);
        if constexpr (Raw) {
            const auto e = vrsqrteq_f64(a);
            return as<V>(vmulq_f64(e, vrsqrtsq_f64(vmulq_f64(e, e), a)));
        }
        else {
            return as<V>(vdivq_f64(vdupq_n_f64(1.0), vsqrtq_f64(a)));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V floor_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vrndmq_f32(neon_f32(x)));
    else                                  return as<V>(vrndmq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V ceil_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vrndpq_f32(neon_f32(x)));
    else                                  return as<V>(vrndpq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V trunc_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vrndq_f32(neon_f32(x)));
    else                                  return as<V>(vrndq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V round_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vrndaq_f32(neon_f32(x)));
    else                                  return as<V>(vrndaq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V nearest_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) return as<V>(vrndnq_f32(neon_f32(x)));
    else                                  return as<V>(vrndnq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn) noexcept {
    if constexpr (std::is_same_v<T, f32>)
        return as<V>(vbslq_u32(vdupq_n_u32(0x80000000u), neon_u32(sgn), neon_u32(mag)));
    else
        return as<V>(vbslq_u64(vdupq_n_u64(0x8000000000000000ull), neon_u64(sgn), neon_u64(mag)));
}

#define RAZE_NEON_UNARY_MASK(NAME)                                                                           \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask) noexcept {                                \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x), mask);                                           \
}                                                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask, V src) noexcept {                         \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x), src, mask);                                       \
}

RAZE_NEON_UNARY_MASK(negate_)
RAZE_NEON_UNARY_MASK(abs_)

#define RAZE_NEON_FP_UNARY_MASK(NAME)                                                                        \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                        \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask) noexcept {                                \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x), mask);                                           \
}                                                                                                            \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                        \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask, V src) noexcept {                         \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x), src, mask);                                       \
}

RAZE_NEON_FP_UNARY_MASK(sqrt_)
RAZE_NEON_FP_UNARY_MASK(floor_)
RAZE_NEON_FP_UNARY_MASK(ceil_)
RAZE_NEON_FP_UNARY_MASK(trunc_)
RAZE_NEON_FP_UNARY_MASK(round_)
RAZE_NEON_FP_UNARY_MASK(nearest_)

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(rcp_<ISA, T, Raw>(armneon_tag{}, x), mask);
}
template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rcp_(armneon_tag, V x, M mask, V src) noexcept {
    return neon_select_raw(rcp_<ISA, T, Raw>(armneon_tag{}, x), src, mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(rsqrt_<ISA, T, Raw>(armneon_tag{}, x), mask);
}
template <arch::ISA ISA, std::floating_point T, bool Raw, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(armneon_tag, V x, M mask, V src) noexcept {
    return neon_select_raw(rsqrt_<ISA, T, Raw>(armneon_tag{}, x), src, mask);
}

#define RAZE_NEON_BINARY_MASK(NAME, CONSTR)                                                                  \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
    CONSTR                                                                                                   \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask) noexcept {                           \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y), mask);                                        \
}                                                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
    CONSTR                                                                                                   \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask, V src) noexcept {                    \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y), src, mask);                                    \
}

RAZE_NEON_BINARY_MASK(add_, )
RAZE_NEON_BINARY_MASK(sub_, )
RAZE_NEON_BINARY_MASK(mul_, )
RAZE_NEON_BINARY_MASK(vertical_min_, )
RAZE_NEON_BINARY_MASK(vertical_max_, )

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(div_<ISA, T>(armneon_tag{}, x, y), mask);
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(div_<ISA, T>(armneon_tag{}, x, y), src, mask);
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y, M mask) noexcept {
    return neon_selectz_raw(div_<ISA, T>(armneon_tag{}, x, y), mask);
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V div_(armneon_tag, V x, T y, M mask, V src) noexcept {
    return neon_select_raw(div_<ISA, T>(armneon_tag{}, x, y), src, mask);
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn, M mask) noexcept {
    return neon_selectz_raw(copysign_<ISA, T>(armneon_tag{}, mag, sgn), mask);
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn, M mask, V src) noexcept {
    return neon_select_raw(copysign_<ISA, T>(armneon_tag{}, mag, sgn), src, mask);
}

#define RAZE_NEON_TERNARY_MASK(NAME)                                                                         \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                        \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, V z, M mask) noexcept {                      \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y, z), mask);                                     \
}                                                                                                            \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                        \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, V z, M mask, V src) noexcept {               \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y, z), src, mask);                                 \
}

RAZE_NEON_TERNARY_MASK(fma_)
RAZE_NEON_TERNARY_MASK(fms_)
RAZE_NEON_TERNARY_MASK(fnma_)
RAZE_NEON_TERNARY_MASK(fnms_)

#undef RAZE_NEON_UNARY_MASK
#undef RAZE_NEON_FP_UNARY_MASK
#undef RAZE_NEON_BINARY_MASK
#undef RAZE_NEON_TERNARY_MASK

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif