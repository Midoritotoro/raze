#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_TRIG_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_TRIG_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#include <numbers>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> x86m_sincos_reduced(V r) noexcept {
    const V r2 = x86m_mul<ISA, T>(r, r);
    const V r3 = x86m_mul<ISA, T>(r2, r);
    if constexpr (ps<T>) {
        const V sp = x86m_horner<ISA, T, V>(r2,
            T(-0x1.555556p-3f), T(0x1.111112p-7f), T(-0x1.a01a02p-13f), T(0x1.71de3ap-19f));
        const V cp = x86m_horner<ISA, T, V>(r2,
            T(0x1.555556p-5f), T(-0x1.6c16c2p-10f), T(0x1.a01a02p-16f), T(-0x1.27e4fcp-22f));
        const V sin_r = x86m_fmadd<ISA, T>(sp, r3, r);
        const V cos_r = x86m_fmadd<ISA, T>(cp, x86m_mul<ISA, T>(r2, r2), x86m_fnmadd<ISA, T>(x86m_set1<ISA, T, V>(0.5f), r2, x86m_set1<ISA, T, V>(1.0f)));
        return { sin_r, cos_r };
    }
    else {
        const V sp = x86m_horner<ISA, T, V>(r2,
            T(-0x1.5555555555555p-3), T(0x1.1111111111111p-7), T(-0x1.a01a01a01a01ap-13),
            T(0x1.71de3a556c734p-19), T(-0x1.ae64567f544e4p-26), T(0x1.6124613a86d09p-33),
            T(-0x1.ae7f3e733b81fp-41), T(0x1.952c77030ad4ap-49));
        const V cp = x86m_horner<ISA, T, V>(r2,
            T(0x1.5555555555555p-5), T(-0x1.6c16c16c16c17p-10), T(0x1.a01a01a01a01ap-16),
            T(-0x1.27e4fb7789f5cp-22), T(0x1.1eed8eff8d898p-29), T(-0x1.93974a8c07c9dp-37),
            T(0x1.ae7f3e733b81fp-45));
        const V sin_r = x86m_fmadd<ISA, T>(sp, r3, r);
        const V cos_r = x86m_fmadd<ISA, T>(cp, x86m_mul<ISA, T>(r2, r2), x86m_fnmadd<ISA, T>(x86m_set1<ISA, T, V>(0.5), r2, x86m_set1<ISA, T, V>(1.0)));
        return { sin_r, cos_r };
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> x86m_sincospi_reduced(V r) noexcept {
    // sin(pi*r) and cos(pi*r) for |r| <= 0.25
    const V r2 = x86m_mul<ISA, T>(r, r);
    const V r3 = x86m_mul<ISA, T>(r2, r);
    const V r4 = x86m_mul<ISA, T>(r2, r2);
    if constexpr (ps<T>) {
        constexpr T pi_hi = T(0x1.922000p+1f);
        constexpr T pi_lo = T(-0x1.5777a6p-12f);
        const V sp = x86m_horner<ISA, T, V>(r2,
            T(-0x1.4abbcep+2f), T(0x1.466bc6p+1f), T(-0x1.32d2ccp-1f), T(0x1.507834p-4f));
        const V cp = x86m_horner<ISA, T, V>(r2,
            T(0x1.03c1fp+2f), T(-0x1.55d3c8p+0f), T(0x1.e1f506p-3f), T(-0x1.a6d1f2p-6f));
        const V sr = x86m_fmadd<ISA, T>(sp, r3, x86m_fmadd<ISA, T>(r, x86m_set1<ISA, T, V>(pi_lo), x86m_mul<ISA, T>(r, x86m_set1<ISA, T, V>(pi_hi))));
        const V cr = x86m_fmadd<ISA, T>(cp, r4, x86m_fnmadd<ISA, T>(x86m_set1<ISA, T, V>(T(0x1.3bd3ccp+2f)), r2, x86m_set1<ISA, T, V>(1.0f)));
        return { sr, cr };
    }
    else {
        constexpr T pi_hi = T(0x1.921fb54000000p+1);
        constexpr T pi_lo = T(0x1.10b4611a62633p-27);
        const V sp = x86m_horner<ISA, T, V>(r2,
            T(-0x1.4abbce625be52p+2), T(0x1.466bc6775aae1p+1), T(-0x1.32d2cce62bd84p-1),
            T(0x1.50783487ee77fp-4), T(-0x1.e3074fde8871cp-8), T(0x1.e8f434d018d5fp-12),
            T(-0x1.6fadb9f155740p-16), T(0x1.aaec32af93355p-21));
        const V cp = x86m_horner<ISA, T, V>(r2,
            T(0x1.03c1f081b5ac3p+2), T(-0x1.55d3c7e3cbff9p+0), T(0x1.e1f506891bab8p-3),
            T(-0x1.a6d1f2a204a89p-6), T(0x1.f9d38a3763cbep-10), T(-0x1.b6e24f44b128bp-14),
            T(0x1.20c62c2f2d7f1p-18), T(-0x1.2a0c591af8310p-23));
        const V sr = x86m_fmadd<ISA, T>(sp, r3, x86m_fmadd<ISA, T>(r, x86m_set1<ISA, T, V>(pi_lo), x86m_mul<ISA, T>(r, x86m_set1<ISA, T, V>(pi_hi))));
        const V cr = x86m_fmadd<ISA, T>(cp, r4, x86m_fnmadd<ISA, T>(x86m_set1<ISA, T, V>(T(0x1.3bd3cc9be45dep+2)), r2, x86m_set1<ISA, T, V>(1.0)));
        return { sr, cr };
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_always_inline void x86m_trig_reduce(V x, V& r, x86m_ivec_t<sizeof(V)>& qi) noexcept {
    constexpr T inv_pio2 = ps<T> ? T(0x1.45f306p-1f) : T(0x1.45f306dc9c883p-1);
    const V q = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(x, x86m_set1<ISA, T, V>(inv_pio2)));
    qi = x86m_cvt_fp_to_int<ISA, T, V>(q);
    if constexpr (ps<T>) {
        const V p1 = x86m_set1<ISA, T, V>(T(0x1.92p+0f));
        const V p2 = x86m_set1<ISA, T, V>(T(0x1.fb4p-12f));
        const V p3 = x86m_set1<ISA, T, V>(T(0x1.4442d2p-24f));
        r = x86m_fnmadd<ISA, T>(q, p1, x);
        r = x86m_fnmadd<ISA, T>(q, p2, r);
        r = x86m_fnmadd<ISA, T>(q, p3, r);
    }
    else {
        const V p1 = x86m_set1<ISA, T, V>(T(0x1.921fb54400000p+0));
        const V p2 = x86m_set1<ISA, T, V>(T(0x1.0b46118000000p-34));
        const V p3 = x86m_set1<ISA, T, V>(T(0x1.313198a2e0370p-61));
        r = x86m_fnmadd<ISA, T>(q, p1, x);
        r = x86m_fnmadd<ISA, T>(q, p2, r);
        r = x86m_fnmadd<ISA, T>(q, p3, r);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_always_inline void x86m_trigpi_reduce(V x, V& r, x86m_ivec_t<sizeof(V)>& qi) noexcept {
    const V q = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(x, x86m_set1<ISA, T, V>(T(2))));
    qi = x86m_cvt_fp_to_int<ISA, T, V>(q);
    r = x86m_fnmadd<ISA, T>(q, x86m_set1<ISA, T, V>(T(0.5)), x);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_trig_slow_mask(V x) noexcept {
    constexpr T max_fast = ps<T> ? T(4096.0f) : T(1.0e7);
    const auto nan_m = x86m_is_nan<ISA, T>(x);
    const auto big_m = x86m_cmp_gt<ISA, T>(x86m_abs<ISA, T>(x), x86m_set1<ISA, T, V>(max_fast));
    return x86m_mask_or<ISA, T, V>(big_m, nan_m);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_q_is_odd(x86m_ivec_t<sizeof(V)> qi) noexcept {
    const auto one = x86m_set1_i<ISA, T, V>(1);
    return x86m_icmpeq<ISA, T, V>(x86m_iand<ISA, T, V>(qi, one), one);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_q_sign_bit(x86m_ivec_t<sizeof(V)> qi) noexcept {
    constexpr int sh = ps<T> ? 30 : 62;
    return x86m_and<ISA, T>(as<V>(x86m_islli<ISA, T, V, sh>(qi)), x86m_set1<ISA, T, V>(T(-0.0)));
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sin_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::sin(x);
    else {
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trig_reduce<ISA, T>(x, r, qi);
        auto [sin_r, cos_r] = x86m_sincos_reduced<ISA, T>(r);
        V res = x86m_xor<ISA, T>(x86m_select<ISA, T>(x86m_q_is_odd<ISA, T, V>(qi), cos_r, sin_r), x86m_q_sign_bit<ISA, T, V>(qi));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, res);
        return x86m_eval_slow<ISA, T>(x, res, x86m_trig_slow_mask<ISA, T>(x), [](T v) raze_always_inline_lambda { return std::sin(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V cos_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::cos(x);
    else {
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trig_reduce<ISA, T>(x, r, qi);
        auto [sin_r, cos_r] = x86m_sincos_reduced<ISA, T>(r);
        V res = x86m_xor<ISA, T>(x86m_select<ISA, T>(x86m_q_is_odd<ISA, T, V>(qi), sin_r, cos_r),
            x86m_q_sign_bit<ISA, T, V>(x86m_iadd<ISA, T, V>(qi, x86m_set1_i<ISA, T, V>(1))));
        if constexpr (Fast) return res;
        return x86m_eval_slow<ISA, T>(x, res, x86m_trig_slow_mask<ISA, T>(x), [](T v) raze_always_inline_lambda { return std::cos(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return { std::sin(x), std::cos(x) };
    else {
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trig_reduce<ISA, T>(x, r, qi);
        auto [sin_r, cos_r] = x86m_sincos_reduced<ISA, T>(r);
        const auto swap = x86m_q_is_odd<ISA, T, V>(qi);
        V s = x86m_xor<ISA, T>(x86m_select<ISA, T>(swap, cos_r, sin_r), x86m_q_sign_bit<ISA, T, V>(qi));
        V c = x86m_xor<ISA, T>(x86m_select<ISA, T>(swap, sin_r, cos_r),
            x86m_q_sign_bit<ISA, T, V>(x86m_iadd<ISA, T, V>(qi, x86m_set1_i<ISA, T, V>(1))));
        if constexpr (Fast) return { s, c };
        s = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, s);
        const auto slow = x86m_trig_slow_mask<ISA, T>(x);
        if (x86m_any<ISA, T, V>(slow)) [[unlikely]] {
            s = x86m_eval_slow<ISA, T>(x, s, slow, [](T v) raze_always_inline_lambda { return std::sin(v); });
            c = x86m_eval_slow<ISA, T>(x, c, slow, [](T v) raze_always_inline_lambda { return std::cos(v); });
        }
        return { s, c };
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V tan_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::tan(x);
    else {
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trig_reduce<ISA, T>(x, r, qi);
        auto [sin_r, cos_r] = x86m_sincos_reduced<ISA, T>(r);
        const auto swap = x86m_q_is_odd<ISA, T, V>(qi);
        V res = x86m_div<ISA, T>(x86m_select<ISA, T>(swap, x86m_neg<ISA, T>(cos_r), sin_r), x86m_select<ISA, T>(swap, sin_r, cos_r));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, res);
        return x86m_eval_slow<ISA, T>(x, res, x86m_trig_slow_mask<ISA, T>(x), [](T v) raze_always_inline_lambda { return std::tan(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V cot_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_cot(x);
    else {
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trig_reduce<ISA, T>(x, r, qi);
        auto [sin_r, cos_r] = x86m_sincos_reduced<ISA, T>(r);
        const auto swap = x86m_q_is_odd<ISA, T, V>(qi);
        V res = x86m_div<ISA, T>(x86m_select<ISA, T>(swap, x86m_neg<ISA, T>(sin_r), cos_r), x86m_select<ISA, T>(swap, cos_r, sin_r));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()),
            x86m_or<ISA, T>(x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), x86m_signmask_of<ISA, T>(x)), res);
        return x86m_eval_slow<ISA, T>(x, res, x86m_trig_slow_mask<ISA, T>(x), [](T v) raze_always_inline_lambda { return cpu_scalar_cot(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sinpi_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_sinpi(x);
    else {
        constexpr T int_lim = ps<T> ? T(0x1.0p23f) : T(0x1.0p52);
        const V zero = x86m_zero<ISA, T, V>();
        const V ax = x86m_abs<ISA, T>(x);
        const V xs = Fast ? ax : x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim)), zero, ax);
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trigpi_reduce<ISA, T>(xs, r, qi);
        auto [sr, cr] = x86m_sincospi_reduced<ISA, T>(r);
        V res = x86m_xor<ISA, T>(x86m_select<ISA, T>(x86m_q_is_odd<ISA, T, V>(qi), cr, sr), x86m_q_sign_bit<ISA, T, V>(qi));
        if constexpr (Fast) return x86m_xor<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        res = x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim)), zero, res);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(res, zero), zero, res);
        res = x86m_xor<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_not_finite<ISA, T>(ax), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V cospi_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_cospi(x);
    else {
        constexpr T even_lim = ps<T> ? T(0x1.0p24f) : T(0x1.0p53);
        constexpr T int_lim = ps<T> ? T(0x1.0p23f) : T(0x1.0p52);
        const V zero = x86m_zero<ISA, T, V>();
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V ax = x86m_abs<ISA, T>(x);
        const V xs = Fast ? ax : x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim)), zero, ax);
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trigpi_reduce<ISA, T>(xs, r, qi);
        auto [sr, cr] = x86m_sincospi_reduced<ISA, T>(r);
        V res = x86m_xor<ISA, T>(x86m_select<ISA, T>(x86m_q_is_odd<ISA, T, V>(qi), sr, cr),
            x86m_q_sign_bit<ISA, T, V>(x86m_iadd<ISA, T, V>(qi, x86m_set1_i<ISA, T, V>(1))));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(res, zero), zero, res);
        const auto is_int = x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim));
        const auto is_even = x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(even_lim));
        const auto odd_int = x86m_icmpeq<ISA, T, V>(x86m_iand<ISA, T, V>(as<x86m_ivec_t<sizeof(V)>>(ax), x86m_set1_i<ISA, T, V>(1)), x86m_set1_i<ISA, T, V>(1));
        const V int_res = x86m_select<ISA, T>(is_even, one, x86m_select<ISA, T>(odd_int, x86m_neg<ISA, T>(one), one));
        res = x86m_select<ISA, T>(is_int, int_res, res);
        return x86m_select<ISA, T>(x86m_is_not_finite<ISA, T>(ax), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return { cpu_scalar_sinpi(x), cpu_scalar_cospi(x) };
    else {
        constexpr T even_lim = ps<T> ? T(0x1.0p24f) : T(0x1.0p53);
        constexpr T int_lim = ps<T> ? T(0x1.0p23f) : T(0x1.0p52);
        const V zero = x86m_zero<ISA, T, V>();
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V ax = x86m_abs<ISA, T>(x);
        const V xs = Fast ? ax : x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim)), zero, ax);
        V r; x86m_ivec_t<sizeof(V)> qi;
        x86m_trigpi_reduce<ISA, T>(xs, r, qi);
        auto [sr, cr] = x86m_sincospi_reduced<ISA, T>(r);
        const auto swap = x86m_q_is_odd<ISA, T, V>(qi);
        V s = x86m_xor<ISA, T>(x86m_select<ISA, T>(swap, cr, sr), x86m_q_sign_bit<ISA, T, V>(qi));
        V c = x86m_xor<ISA, T>(x86m_select<ISA, T>(swap, sr, cr),
            x86m_q_sign_bit<ISA, T, V>(x86m_iadd<ISA, T, V>(qi, x86m_set1_i<ISA, T, V>(1))));
        if constexpr (Fast) return { x86m_xor<ISA, T>(s, x86m_signmask_of<ISA, T>(x)), c };
        const auto is_int = x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(int_lim));
        const auto is_even = x86m_cmp_ge<ISA, T>(ax, x86m_set1<ISA, T, V>(even_lim));
        const auto odd_int = x86m_icmpeq<ISA, T, V>(x86m_iand<ISA, T, V>(as<x86m_ivec_t<sizeof(V)>>(ax), x86m_set1_i<ISA, T, V>(1)), x86m_set1_i<ISA, T, V>(1));
        const V int_c = x86m_select<ISA, T>(is_even, one, x86m_select<ISA, T>(odd_int, x86m_neg<ISA, T>(one), one));
        s = x86m_select<ISA, T>(is_int, zero, s);
        s = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(s, zero), zero, s);
        s = x86m_xor<ISA, T>(s, x86m_signmask_of<ISA, T>(x));
        c = x86m_select<ISA, T>(is_int, int_c, x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(c, zero), zero, c));
        const auto nf = x86m_is_not_finite<ISA, T>(ax);
        const V nan = x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN());
        return { x86m_select<ISA, T>(nf, nan, s), x86m_select<ISA, T>(nf, nan, c) };
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V tanpi_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_tanpi(x);
    else {
        if constexpr (Fast) {
            auto [s, c] = sincospi_<ISA, T, true>(x86_tag{}, x);
            return x86m_div<ISA, T>(s, c);
        }
        auto [s, c] = sincospi_<ISA, T, false>(x86_tag{}, x);
        const V res = x86m_div<ISA, T>(s, c);
        const V inf = x86m_or<ISA, T>(x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), x86m_signmask_of<ISA, T>(s));
        return x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(c, x86m_zero<ISA, T, V>()), inf, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sinc_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_sinc(x);
    else {
        constexpr T pi = ps<T> ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
        constexpr T pi2_6 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 6.0L);
        constexpr T pi4_120 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 120.0L);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const V x2 = x86m_mul<ISA, T>(x, x);
        const V small_r = x86m_fnmadd<ISA, T>(x2, x86m_fnmadd<ISA, T>(x2, x86m_set1<ISA, T, V>(pi4_120), x86m_set1<ISA, T, V>(pi2_6)), one);
        const V xs = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, x86m_zero<ISA, T, V>()), one, x);
        V res = x86m_div<ISA, T>(sinpi_<ISA, T, Fast>(x86_tag{}, xs), x86m_mul<ISA, T>(xs, x86m_set1<ISA, T, V>(pi)));
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(a, x86m_set1<ISA, T, V>(ps<T> ? T(1e-3f) : T(1e-4))), small_r, res);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(a), x86m_zero<ISA, T, V>(), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V deg2rad_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_deg2rad(x);
    else return x86m_mul<ISA, T>(x, x86m_set1<ISA, T, V>(static_cast<T>(std::numbers::pi_v<long double> / 180.0L)));
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V rad2deg_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_rad2deg(x);
    else return x86m_mul<ISA, T>(x, x86m_set1<ISA, T, V>(static_cast<T>(180.0L / std::numbers::pi_v<long double>)));
}

#define RAZE_X86_MATH_MASK_TRIG_F(NAME)                                                                       \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}

#define RAZE_X86_MATH_MASK_TRIG(NAME)                                                                         \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), mask);                                      \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), src, mask);                                 \
}

RAZE_X86_MATH_MASK_TRIG_F(sin_)
RAZE_X86_MATH_MASK_TRIG_F(cos_)
RAZE_X86_MATH_MASK_TRIG_F(tan_)
RAZE_X86_MATH_MASK_TRIG_F(cot_)
RAZE_X86_MATH_MASK_TRIG_F(sinpi_)
RAZE_X86_MATH_MASK_TRIG_F(cospi_)
RAZE_X86_MATH_MASK_TRIG_F(tanpi_)
RAZE_X86_MATH_MASK_TRIG_F(sinc_)
RAZE_X86_MATH_MASK_TRIG(deg2rad_)
RAZE_X86_MATH_MASK_TRIG(rad2deg_)

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(x86_tag, V x, M mask) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(x86_tag{}, x);
    return { select_<ISA, T>(x86_tag{}, s, mask), select_<ISA, T>(x86_tag{}, c, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(x86_tag, V x, M mask, V src_s, V src_c) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(x86_tag{}, x);
    return { select_<ISA, T>(x86_tag{}, s, src_s, mask), select_<ISA, T>(x86_tag{}, c, src_c, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(x86_tag, V x, M mask) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(x86_tag{}, x);
    return { select_<ISA, T>(x86_tag{}, s, mask), select_<ISA, T>(x86_tag{}, c, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(x86_tag, V x, M mask, V src_s, V src_c) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(x86_tag{}, x);
    return { select_<ISA, T>(x86_tag{}, s, src_s, mask), select_<ISA, T>(x86_tag{}, c, src_c, mask) };
}

#undef RAZE_X86_MATH_MASK_TRIG_F
#undef RAZE_X86_MATH_MASK_TRIG

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
