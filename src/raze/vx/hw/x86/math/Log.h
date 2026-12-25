#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_LOG_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_LOG_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_log_poly_tail(V u) noexcept {
    // Returns log((1+u)/(1-u)) - 2u = u^3 * P(u^2)
    const V u2 = x86m_mul<ISA, T>(u, u);
    const V u3 = x86m_mul<ISA, T>(u2, u);
    if constexpr (ps<T>) {
        const V p = x86m_horner<ISA, T, V>(u2,
            T(0x1.555556p-1f), T(0x1.99999ap-2f), T(0x1.249249p-2f), T(0x1.c71c72p-3f));
        return x86m_mul<ISA, T>(u3, p);
    }
    else {
        const V p = x86m_horner<ISA, T, V>(u2,
            T(0x1.5555555555555p-1), T(0x1.999999999999ap-2), T(0x1.2492492492492p-2),
            T(0x1.c71c71c71c71cp-3), T(0x1.745d1745d1746p-3), T(0x1.3b13b13b13b14p-3),
            T(0x1.1111111111111p-3), T(0x1.e1e1e1e1e1e1ep-4), T(0x1.af286bca1af28p-4),
            T(0x1.8618618618618p-4), T(0x1.642c8590b2164p-4), T(0x1.47ae147ae147bp-4));
        return x86m_mul<ISA, T>(u3, p);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_log_series(V u) noexcept {
    return x86m_add<ISA, T>(x86m_add<ISA, T>(u, u), x86m_log_poly_tail<ISA, T>(u));
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_type V>
raze_always_inline void x86m_log_core(V x, V& ef, V& log_m) noexcept {
    constexpr T sqrt2 = ps<T> ? T(0x1.6a09e6p+0f) : T(0x1.6a09e667f3bcdp+0);
    x86m_ivec_t<sizeof(V)> ei;
    V m = Fast ? x86m_normalize_pos_fast<ISA, T>(x, ei) : x86m_normalize_pos<ISA, T>(x, ei);
    const auto big = x86m_cmp_gt<ISA, T>(m, x86m_set1<ISA, T, V>(sqrt2));
    m = x86m_select<ISA, T>(big, x86m_mul<ISA, T>(m, x86m_set1<ISA, T, V>(T(0.5))), m);
    ef = x86m_cvt_int_to_fp<ISA, T, V>(ei);
    ef = x86m_select<ISA, T>(big, x86m_add<ISA, T>(ef, x86m_set1<ISA, T, V>(T(1))), ef);
    const V one = x86m_set1<ISA, T, V>(T(1));
    const V u = x86m_div<ISA, T>(x86m_sub<ISA, T>(m, one), x86m_add<ISA, T>(m, one));
    log_m = x86m_log_series<ISA, T>(u);
}

// High-precision ln(x) = hi + lo for positive finite x (extra ~10+ bits for tgamma Stirling)
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_always_inline void x86m_log_hilo(V x, V& hi, V& lo) noexcept {
    constexpr T sqrt2 = ps<T> ? T(0x1.6a09e6p+0f) : T(0x1.6a09e667f3bcdp+0);
    constexpr T ln2_hi = ps<T> ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = ps<T> ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    x86m_ivec_t<sizeof(V)> ei;
    V m = x86m_normalize_pos<ISA, T>(x, ei);
    const auto big = x86m_cmp_gt<ISA, T>(m, x86m_set1<ISA, T, V>(sqrt2));
    m = x86m_select<ISA, T>(big, x86m_mul<ISA, T>(m, x86m_set1<ISA, T, V>(T(0.5))), m);
    V ef = x86m_cvt_int_to_fp<ISA, T, V>(ei);
    ef = x86m_select<ISA, T>(big, x86m_add<ISA, T>(ef, x86m_set1<ISA, T, V>(T(1))), ef);
    const V one = x86m_set1<ISA, T, V>(T(1));
    const V num = x86m_sub<ISA, T>(m, one);
    const V den = x86m_add<ISA, T>(m, one);
    const V u = x86m_div<ISA, T>(num, den);
    const V u_err = x86m_div<ISA, T>(x86m_sub<ISA, T>(x86m_sub<ISA, T>(num, x86m_mul<ISA, T>(u, den)),
        x86m_twoprod_err<ISA, T>(u, den, x86m_mul<ISA, T>(u, den))), den);
    const V two_u = x86m_add<ISA, T>(u, u);
    const V lm_lo = x86m_add<ISA, T>(x86m_add<ISA, T>(u_err, u_err), x86m_log_poly_tail<ISA, T>(u));
    const V e_hi = x86m_mul<ISA, T>(ef, x86m_set1<ISA, T, V>(ln2_hi));
    const V e_lo = x86m_mul<ISA, T>(ef, x86m_set1<ISA, T, V>(ln2_lo));
    // TwoSum(e_hi, two_u)
    const V s = x86m_add<ISA, T>(e_hi, two_u);
    const V v = x86m_sub<ISA, T>(s, e_hi);
    const V e_s = x86m_add<ISA, T>(x86m_sub<ISA, T>(e_hi, x86m_sub<ISA, T>(s, v)), x86m_sub<ISA, T>(two_u, v));
    const V lo_sum = x86m_add<ISA, T>(x86m_add<ISA, T>(e_s, lm_lo), e_lo);
    hi = x86m_add<ISA, T>(s, lo_sum);
    lo = x86m_sub<ISA, T>(lo_sum, x86m_sub<ISA, T>(hi, s));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_log_specials(V x, V res) noexcept {
    const V zero = x86m_zero<ISA, T, V>();
    const V inf = x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity());
    const V nan = x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN());
    res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, inf), inf, res);
    res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, zero), x86m_neg<ISA, T>(inf), res);
    res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, zero), nan, res);
    return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V log_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::log(x);
    else {
        constexpr T ln2_hi = ps<T> ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
        constexpr T ln2_lo = ps<T> ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
        V ef, log_m;
        x86m_log_core<ISA, T, Fast>(x, ef, log_m);
        const V res = x86m_fmadd<ISA, T>(ef, x86m_set1<ISA, T, V>(ln2_hi),
            x86m_fmadd<ISA, T>(ef, x86m_set1<ISA, T, V>(ln2_lo), log_m));
        if constexpr (Fast) return res;
        return x86m_log_specials<ISA, T>(x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V log2_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::log2(x);
    else {
        constexpr T log2e = ps<T> ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
        V ef, log_m;
        x86m_log_core<ISA, T, Fast>(x, ef, log_m);
        const V res = x86m_fmadd<ISA, T>(log_m, x86m_set1<ISA, T, V>(log2e), ef);
        if constexpr (Fast) return res;
        return x86m_log_specials<ISA, T>(x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V log10_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::log10(x);
    else {
        constexpr T log10_2_hi = ps<T> ? T(0x1.344000p-2f) : T(0x1.34413509f0000p-2);
        constexpr T log10_2_lo = ps<T> ? T(0x1.3509f8p-18f) : T(0x1.e7fbcc47c4acdp-40);
        constexpr T log10e = ps<T> ? T(0x1.bcb7b2p-2f) : T(0x1.bcb7b1526e50ep-2);
        V ef, log_m;
        x86m_log_core<ISA, T, Fast>(x, ef, log_m);
        const V res = x86m_fmadd<ISA, T>(ef, x86m_set1<ISA, T, V>(log10_2_hi),
            x86m_fmadd<ISA, T>(ef, x86m_set1<ISA, T, V>(log10_2_lo),
                x86m_mul<ISA, T>(log_m, x86m_set1<ISA, T, V>(log10e))));
        if constexpr (Fast) return res;
        return x86m_log_specials<ISA, T>(x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V log1p_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::log1p(x);
    else {
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V s = x86m_div<ISA, T>(x, x86m_add<ISA, T>(two, x));
        const V small_res = x86m_log_series<ISA, T>(s);

        const V u = x86m_add<ISA, T>(one, x);
        const V c = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(T(1.0e8))),
            x86m_sub<ISA, T>(x86m_sub<ISA, T>(u, one), x), x86m_zero<ISA, T, V>());
        const V corr = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(u, x86m_zero<ISA, T, V>()),
            x86m_div<ISA, T>(c, u), x86m_zero<ISA, T, V>());
        const V large_res = x86m_sub<ISA, T>(log_<ISA, T, Fast>(x86_tag{}, u), corr);

        const auto is_small = x86m_cmp_le<ISA, T>(x86m_abs<ISA, T>(x), x86m_set1<ISA, T, V>(T(0.35)));
        V res = x86m_select<ISA, T>(is_small, small_res, large_res);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

#define RAZE_X86_MATH_MASK_LOG(NAME)                                                                          \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}

RAZE_X86_MATH_MASK_LOG(log_)
RAZE_X86_MATH_MASK_LOG(log2_)
RAZE_X86_MATH_MASK_LOG(log10_)
RAZE_X86_MATH_MASK_LOG(log1p_)

#undef RAZE_X86_MATH_MASK_LOG

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
