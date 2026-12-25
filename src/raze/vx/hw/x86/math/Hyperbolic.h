#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_HYPERBOLIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_HYPERBOLIC_H_
#include <src/raze/vx/hw/x86/math/Exp.h>
#include <src/raze/vx/hw/x86/math/Log.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sinh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::sinh(x);
    else {
        constexpr T half_ovf = ps<T> ? T(88.0f) : T(709.0);
        const V half = x86m_set1<ISA, T, V>(T(0.5));
        const V a = x86m_abs<ISA, T>(x);
        const V a2 = x86m_mul<ISA, T>(a, a);
        const V a3 = x86m_mul<ISA, T>(a2, a);
        V small_r;
        if constexpr (ps<T>)
            small_r = x86m_fmadd<ISA, T>(x86m_horner<ISA, T, V>(a2,
                T(0x1.555556p-3f), T(0x1.111112p-7f), T(0x1.a01a02p-13f), T(0x1.71de3ap-19f), T(0x1.ae6456p-26f)), a3, a);
        else
            small_r = x86m_fmadd<ISA, T>(x86m_horner<ISA, T, V>(a2,
                T(0x1.5555555555555p-3), T(0x1.1111111111111p-7), T(0x1.a01a01a01a01ap-13),
                T(0x1.71de3a556c734p-19), T(0x1.ae64567f544e4p-26), T(0x1.6124613a86d09p-33),
                T(0x1.ae7f3e733b81fp-41), T(0x1.952c77030ad4ap-49), T(0x1.2f49b46814157p-57),
                T(0x1.71b8ef6dcf572p-66)), a3, a);

        const V e = exp_<ISA, T, Fast>(x86_tag{}, a);
        const V med_r = x86m_mul<ISA, T>(half, x86m_sub<ISA, T>(e, x86m_div<ISA, T>(x86m_set1<ISA, T, V>(T(1)), e)));
        V res = x86m_select<ISA, T>(x86m_cmp_le<ISA, T>(a, x86m_set1<ISA, T, V>(T(1))), small_r, med_r);
        if constexpr (Fast) return x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        const V h = exp_<ISA, T, false>(x86_tag{}, x86m_mul<ISA, T>(a, half));
        const V big_r = x86m_mul<ISA, T>(x86m_mul<ISA, T>(half, h), h);
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(half_ovf)), big_r, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V cosh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::cosh(x);
    else {
        constexpr T half_ovf = ps<T> ? T(88.0f) : T(709.0);
        const V half = x86m_set1<ISA, T, V>(T(0.5));
        const V a = x86m_abs<ISA, T>(x);
        const V e = exp_<ISA, T, Fast>(x86_tag{}, a);
        const V med_r = x86m_mul<ISA, T>(half, x86m_add<ISA, T>(e, x86m_div<ISA, T>(x86m_set1<ISA, T, V>(T(1)), e)));
        if constexpr (Fast) return med_r;
        const V h = exp_<ISA, T, false>(x86_tag{}, x86m_mul<ISA, T>(a, half));
        const V big_r = x86m_mul<ISA, T>(x86m_mul<ISA, T>(half, h), h);
        V res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(half_ovf)), big_r, med_r);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V tanh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::tanh(x);
    else {
        constexpr T sat_lim = ps<T> ? T(9.1f) : T(19.1);
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V a = x86m_abs<ISA, T>(x);
        const V t = expm1_<ISA, T, Fast>(x86_tag{}, x86m_mul<ISA, T>(two, a));
        V res = x86m_div<ISA, T>(t, x86m_add<ISA, T>(t, two));
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(sat_lim)), x86m_set1<ISA, T, V>(T(1)), res);
        if constexpr (Fast) return x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, x86m_zero<ISA, T, V>()), a, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V asinh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::asinh(x);
    else {
        constexpr T ln2 = ps<T> ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
        constexpr T big_lim = ps<T> ? T(0x1.0p12f) : T(0x1.0p27);
        constexpr T small_lim = ps<T> ? T(0x1.0p-12f) : T(0x1.0p-27);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const V a2 = x86m_mul<ISA, T>(a, a);
        const V t_small = x86m_add<ISA, T>(a, x86m_div<ISA, T>(a2, x86m_add<ISA, T>(one, x86m_sqrt<ISA, T>(x86m_add<ISA, T>(one, a2)))));
        V res = log1p_<ISA, T>(x86_tag{}, t_small);
        const V big_res = x86m_add<ISA, T>(log_<ISA, T>(x86_tag{}, a), x86m_set1<ISA, T, V>(ln2));
        res = x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(a, x86m_set1<ISA, T, V>(big_lim)), big_res, res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(a, x86m_set1<ISA, T, V>(small_lim)), a, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V acosh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::acosh(x);
    else {
        constexpr T ln2 = ps<T> ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
        constexpr T big_lim = ps<T> ? T(0x1.0p12f) : T(0x1.0p27);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V xs = x86m_max<ISA, T>(x, one);
        const V ts = x86m_max<ISA, T>(x86m_sub<ISA, T>(x, one), x86m_zero<ISA, T, V>());
        V res = log1p_<ISA, T>(x86_tag{}, x86m_add<ISA, T>(ts, x86m_sqrt<ISA, T>(x86m_fmadd<ISA, T>(ts, ts, x86m_mul<ISA, T>(two, ts)))));
        const V big_res = x86m_add<ISA, T>(log_<ISA, T>(x86_tag{}, xs), x86m_set1<ISA, T, V>(ln2));
        res = x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(xs, x86m_set1<ISA, T, V>(big_lim)), big_res, res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, one), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V atanh_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::atanh(x);
    else {
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V half = x86m_set1<ISA, T, V>(T(0.5));
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V a = x86m_abs<ISA, T>(x);
        const V u = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(a, one), x86m_div<ISA, T>(x86m_mul<ISA, T>(two, a), x86m_sub<ISA, T>(one, a)), x86m_zero<ISA, T, V>());
        V res = x86m_mul<ISA, T>(half, log1p_<ISA, T>(x86_tag{}, u));
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, one), x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, one), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, x86m_zero<ISA, T, V>()), a, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

#define RAZE_X86_MATH_MASK_HYP_F(NAME)                                                                        \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}

#define RAZE_X86_MATH_MASK_HYP(NAME)                                                                          \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), mask);                                      \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), src, mask);                                 \
}

RAZE_X86_MATH_MASK_HYP_F(sinh_)
RAZE_X86_MATH_MASK_HYP_F(cosh_)
RAZE_X86_MATH_MASK_HYP_F(tanh_)
RAZE_X86_MATH_MASK_HYP(asinh_)
RAZE_X86_MATH_MASK_HYP(acosh_)
RAZE_X86_MATH_MASK_HYP(atanh_)

#undef RAZE_X86_MATH_MASK_HYP_F
#undef RAZE_X86_MATH_MASK_HYP

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
