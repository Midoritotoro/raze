#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_SPECIAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_SPECIAL_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#include <src/raze/vx/hw/x86/math/Trig.h>
#include <src/raze/vx/hw/x86/math/Exp.h>
#include <src/raze/vx/hw/x86/math/Log.h>
#include <src/raze/vx/hw/x86/math/Power.h>
#include <src/raze/vx/hw/x86/compare/Greater.h>
#include <src/raze/vx/hw/x86/compare/Less.h>
#include <src/raze/vx/hw/x86/bitwise/RightShift.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_type V>
raze_nodiscard raze_always_inline V x86m_exp_neg_sq(V ax) noexcept {
    const V s16 = x86m_set1<ISA, T, V>(T(16.0));
    const V inv16 = x86m_set1<ISA, T, V>(T(0.0625));
    const V xsq = x86m_mul<ISA, T>(x86m_trunc<ISA, T>(x86m_mul<ISA, T>(ax, s16)), inv16);
    const V del = x86m_mul<ISA, T>(x86m_sub<ISA, T>(ax, xsq), x86m_add<ISA, T>(ax, xsq));
    const V e1 = exp_<ISA, T, Fast>(x86_tag{}, x86m_neg<ISA, T>(x86m_mul<ISA, T>(xsq, xsq)));
    const V e2 = exp_<ISA, T, Fast>(x86_tag{}, x86m_neg<ISA, T>(del));
    return x86m_mul<ISA, T>(e1, e2);
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_type V>
raze_nodiscard raze_always_inline V x86m_cody_erf_core(V x, bool want_erfc) noexcept {
    const V one = x86m_set1<ISA, T, V>(T(1));
    const V two = x86m_set1<ISA, T, V>(T(2));
    const V zero = x86m_zero<ISA, T, V>();
    const V ax = x86m_abs<ISA, T>(x);

    const V y1 = x86m_mul<ISA, T>(ax, ax);
    V n1 = x86m_fmadd<ISA, T>(x86m_set1<ISA, T, V>(T(1.85777706184603153e-1)), y1, x86m_set1<ISA, T, V>(T(3.16112374387056560e00)));
    n1 = x86m_fmadd<ISA, T>(n1, y1, x86m_set1<ISA, T, V>(T(1.13864154151050156e02)));
    n1 = x86m_fmadd<ISA, T>(n1, y1, x86m_set1<ISA, T, V>(T(3.77485237685302021e02)));
    n1 = x86m_fmadd<ISA, T>(n1, y1, x86m_set1<ISA, T, V>(T(3.20937758913846947e03)));
    V d1 = x86m_add<ISA, T>(y1, x86m_set1<ISA, T, V>(T(2.36012909523441209e01)));
    d1 = x86m_fmadd<ISA, T>(d1, y1, x86m_set1<ISA, T, V>(T(2.44024637934444173e02)));
    d1 = x86m_fmadd<ISA, T>(d1, y1, x86m_set1<ISA, T, V>(T(1.28261652607737228e03)));
    d1 = x86m_fmadd<ISA, T>(d1, y1, x86m_set1<ISA, T, V>(T(2.84423683343917062e03)));
    const V r1_raw = x86m_div<ISA, T>(x86m_mul<ISA, T>(x, n1), d1);

    V n2 = x86m_fmadd<ISA, T>(x86m_set1<ISA, T, V>(T(2.15311535474403846e-8)), ax, x86m_set1<ISA, T, V>(T(5.64188496988670089e-1)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(8.88314979438837594e00)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(6.61191906371416295e01)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(2.98635138197400131e02)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(8.81952221241769090e02)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(1.71204761263407058e03)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(2.05107837782607147e03)));
    n2 = x86m_fmadd<ISA, T>(n2, ax, x86m_set1<ISA, T, V>(T(1.23033935479799725e03)));
    V d2 = x86m_add<ISA, T>(ax, x86m_set1<ISA, T, V>(T(1.57449261107098347e01)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(1.17693950891312499e02)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(5.37181101862009858e02)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(1.62138957456669019e03)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(3.29079923573345963e03)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(4.36261909014324716e03)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(3.43936767414372164e03)));
    d2 = x86m_fmadd<ISA, T>(d2, ax, x86m_set1<ISA, T, V>(T(1.23033935480374942e03)));
    const V r2_coef = x86m_div<ISA, T>(n2, d2);

    const V ax_safe = x86m_max<ISA, T>(ax, x86m_set1<ISA, T, V>(T(4.0)));
    const V y3 = x86m_div<ISA, T>(one, x86m_mul<ISA, T>(ax_safe, ax_safe));
    V n3 = x86m_fmadd<ISA, T>(x86m_set1<ISA, T, V>(T(1.63153871373020978e-2)), y3, x86m_set1<ISA, T, V>(T(3.05326634961232344e-1)));
    n3 = x86m_fmadd<ISA, T>(n3, y3, x86m_set1<ISA, T, V>(T(3.60344899949804439e-1)));
    n3 = x86m_fmadd<ISA, T>(n3, y3, x86m_set1<ISA, T, V>(T(1.25781726111229246e-1)));
    n3 = x86m_fmadd<ISA, T>(n3, y3, x86m_set1<ISA, T, V>(T(1.60837851487422766e-2)));
    n3 = x86m_fmadd<ISA, T>(n3, y3, x86m_set1<ISA, T, V>(T(6.58749161529837803e-4)));
    V d3 = x86m_add<ISA, T>(y3, x86m_set1<ISA, T, V>(T(2.56852019228982242e00)));
    d3 = x86m_fmadd<ISA, T>(d3, y3, x86m_set1<ISA, T, V>(T(1.87295284992346047e00)));
    d3 = x86m_fmadd<ISA, T>(d3, y3, x86m_set1<ISA, T, V>(T(5.27905102951428412e-1)));
    d3 = x86m_fmadd<ISA, T>(d3, y3, x86m_set1<ISA, T, V>(T(6.05183413124413191e-2)));
    d3 = x86m_fmadd<ISA, T>(d3, y3, x86m_set1<ISA, T, V>(T(2.33520497626869185e-3)));
    const V inv_sqrtpi = x86m_set1<ISA, T, V>(ps<T> ? T(0x1.20dd76p-1f) : T(0x1.20dd750429b6dp-1));
    const V r3_coef = x86m_div<ISA, T>(x86m_sub<ISA, T>(inv_sqrtpi, x86m_div<ISA, T>(x86m_mul<ISA, T>(y3, n3), d3)), ax_safe);

    const auto m_r1 = x86m_cmp_le<ISA, T>(ax, x86m_set1<ISA, T, V>(T(0.46875)));
    const auto m_r3 = x86m_cmp_gt<ISA, T>(ax, x86m_set1<ISA, T, V>(T(4.0)));
    const V coef = x86m_select<ISA, T>(m_r3, r3_coef, r2_coef);
    const V exp_f = x86m_exp_neg_sq<ISA, T, Fast>(Fast ? ax : x86m_min<ISA, T>(ax, x86m_set1<ISA, T, V>(ps<T> ? T(12.0f) : T(28.0))));
    const V tail = x86m_mul<ISA, T>(exp_f, coef);

    if (!want_erfc) {
        const V r_big = x86m_or<ISA, T>(x86m_sub<ISA, T>(one, tail), x86m_signmask_of<ISA, T>(x));
        V res = x86m_select<ISA, T>(m_r1, r1_raw, r_big);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(ax, x86m_set1<ISA, T, V>(ps<T> ? T(4.0f) : T(6.0))),
            x86m_or<ISA, T>(one, x86m_signmask_of<ISA, T>(x)), res);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, zero), x, res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
    else {
        const V r_tail = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, zero), x86m_sub<ISA, T>(two, tail), tail);
        V res = x86m_select<ISA, T>(m_r1, x86m_sub<ISA, T>(one, r1_raw), r_tail);
        if constexpr (Fast) return res;
        constexpr T erfc_udf = ps<T> ? T(10.1f) : T(27.3);
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(erfc_udf)), zero, res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(-erfc_udf)), two, res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V erf_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::erf(x);
    else return x86m_cody_erf_core<ISA, T, Fast>(x, false);
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V erfc_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::erfc(x);
    else return x86m_cody_erf_core<ISA, T, Fast>(x, true);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_stirling_poly(V x) noexcept {
    const V r = x86m_div<ISA, T>(x86m_set1<ISA, T, V>(T(1)), x);
    const V r2 = x86m_mul<ISA, T>(r, r);
    if constexpr (ps<T>)
        return x86m_mul<ISA, T>(r, x86m_horner<ISA, T, V>(r2,
            T(0x1.555556p-4f), T(-0x1.6c16c2p-9f), T(0x1.a01a02p-11f), T(-0x1.381382p-11f)));
    else
        return x86m_mul<ISA, T>(r, x86m_horner<ISA, T, V>(r2,
            T(0x1.5555555555555p-4), T(-0x1.6c16c16c16c17p-9), T(0x1.a01a01a01a01ap-11),
            T(-0x1.3813813813814p-11), T(0x1.b951e2b18ff23p-11), T(-0x1.f6ab0d9993c7dp-10),
            T(0x1.a41a41a41a41ap-8), T(-0x1.e4286cb0f5398p-6)));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_lgamma_2to3(V z) noexcept {
    const V t = x86m_sub<ISA, T>(z, x86m_set1<ISA, T, V>(T(2)));
    const V u = x86m_fmsub<ISA, T>(x86m_set1<ISA, T, V>(T(2)), t, x86m_set1<ISA, T, V>(T(1)));
    if constexpr (ps<T>)
        return x86m_mul<ISA, T>(t, x86m_horner<ISA, T, V>(u,
            T(5.69365742e-01f), T(1.33790899e-01f), T(-1.12014996e-02f), T(1.35963211e-03f),
            T(-1.93255506e-04f), T(2.99998924e-05f), T(-5.22800741e-06f), T(8.91020218e-07f)));
    else
        return x86m_mul<ISA, T>(t, x86m_horner<ISA, T, V>(u,
            T(0x1.2383e809a67e8p-1), T(0x1.1200f695b0dd9p-3), T(-0x1.6f0ca9a1c293cp-7), T(0x1.646ae6e418dd2p-10),
            T(-0x1.95b1157332d09p-13), T(0x1.f7e4616017dc7p-16), T(-0x1.4a5d13770188ep-18), T(0x1.c135f8ee8a0cdp-21),
            T(-0x1.39576f7996e16p-23), T(0x1.bd75b0c00118dp-26), T(-0x1.414adfb25b4a6p-28), T(0x1.d48f29c20b2d4p-31),
            T(-0x1.5591e2dddbae4p-33), T(0x1.fa287f25c289bp-36), T(-0x1.b7616e90ce003p-38), T(0x1.499f096ed5992p-40)));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_tgamma_2to3(V z) noexcept {
    const V one = x86m_set1<ISA, T, V>(T(1));
    const V t = x86m_sub<ISA, T>(z, x86m_set1<ISA, T, V>(T(2)));
    const V u = x86m_fmsub<ISA, T>(x86m_set1<ISA, T, V>(T(2)), t, one);
    if constexpr (ps<T>)
        return x86m_fmadd<ISA, T>(t, x86m_horner<ISA, T, V>(u,
            T(6.58680778e-01f), T(2.76053744e-01f), T(5.12255046e-02f), T(1.22423044e-02f),
            T(1.46707810e-03f), T(3.05481497e-04f), T(1.88086629e-05f), T(6.30125762e-06f)), one);
    else
        return x86m_fmadd<ISA, T>(t, x86m_horner<ISA, T, V>(u,
            T(0x1.513e9b51ece40p-1), T(0x1.1aadd53f744a6p-2), T(0x1.a3a3c0604d849p-5), T(0x1.9127965143bcfp-7),
            T(0x1.8089121b076bap-10), T(0x1.4082a8ba7ca31p-12), T(0x1.407239f102985p-16), T(0x1.93b25ced5c6f3p-18),
            T(-0x1.044fa374b5c9fp-23), T(0x1.256248d812408p-23), T(-0x1.2155c6920286bp-26), T(0x1.29c789aeb42b3p-28),
            T(-0x1.acce885462fbbp-31), T(0x1.65b4dbd1b92c3p-33), T(-0x1.509e372a3c6dep-35), T(0x1.0ecea0cccec55p-37)), one);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V lgamma_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::lgamma(x);
    else {
        constexpr T hi_fast = ps<T> ? T(1.0e35f) : T(1.0e300);
        constexpr T log_sqrt_2pi = ps<T> ? T(0x1.d67f1cp-1f) : T(0x1.d67f1c864beb4p-1);
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V three = x86m_set1<ISA, T, V>(T(3));
        const V ten = x86m_set1<ISA, T, V>(T(10));
        const V one = x86m_set1<ISA, T, V>(T(1));
        const auto slow = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_cmp_lt<ISA, T>(x, two), x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(hi_fast))),
            x86m_is_not_finite<ISA, T>(x));
        const auto is_small = x86m_cmp_lt<ISA, T>(x, ten);

        // [2, 10): shift down to z in [2, 3), all terms >= 0 -> zero cancellation!
        V z = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(slow, x86m_cmp_ge<ISA, T>(x, ten)), two, x);
        V p = one;
        for (int i = 0; i < 8; ++i) {
            const auto ge3 = x86m_cmp_ge<ISA, T>(z, three);
            const V zm1 = x86m_sub<ISA, T>(z, one);
            p = x86m_select<ISA, T>(ge3, x86m_mul<ISA, T>(p, zm1), p);
            z = x86m_select<ISA, T>(ge3, zm1, z);
        }
        const V lg_small = x86m_add<ISA, T>(x86m_lgamma_2to3<ISA, T>(z), log_<ISA, T>(x86_tag{}, p));

        // [10, hi_fast]: direct Stirling without shifting
        const V y = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(slow, is_small), ten, x);
        const V lg_big = x86m_fmadd<ISA, T>(x86m_sub<ISA, T>(y, x86m_set1<ISA, T, V>(T(0.5))), log_<ISA, T>(x86_tag{}, y),
            x86m_add<ISA, T>(x86m_sub<ISA, T>(x86m_set1<ISA, T, V>(log_sqrt_2pi), y), x86m_stirling_poly<ISA, T>(y)));

        const V res = x86m_select<ISA, T>(is_small, lg_small, lg_big);
        return x86m_eval_slow<ISA, T>(x, res, slow, [](T v) raze_always_inline_lambda { return std::lgamma(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V tgamma_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::tgamma(x);
    else {
        constexpr T hi_fast = ps<T> ? T(34.9f) : T(170.5);
        constexpr T sqrt_2pi = ps<T> ? T(0x1.40d932p+1f) : T(0x1.40d931ff62705p+1);
        constexpr T log2e = ps<T> ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
        constexpr T ln2_hi = ps<T> ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
        constexpr T ln2_lo = ps<T> ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V three = x86m_set1<ISA, T, V>(T(3));
        const V ten = x86m_set1<ISA, T, V>(T(10));
        const auto slow = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(T(0.5))),
                x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(hi_fast))),
            x86m_is_not_finite<ISA, T>(x));
        const auto is_small = x86m_cmp_lt<ISA, T>(x, ten);

        // [0.5, 10): exact Chebyshev on [2, 3) with rational recurrence
        V z = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(slow, x86m_cmp_ge<ISA, T>(x, ten)), two, x);
        V mul_p = one, div_p = one;
        for (int i = 0; i < 2; ++i) {
            const auto lt2 = x86m_cmp_lt<ISA, T>(z, two);
            div_p = x86m_select<ISA, T>(lt2, x86m_mul<ISA, T>(div_p, z), div_p);
            z = x86m_select<ISA, T>(lt2, x86m_add<ISA, T>(z, one), z);
        }
        for (int i = 0; i < 8; ++i) {
            const auto ge3 = x86m_cmp_ge<ISA, T>(z, three);
            const V zm1 = x86m_sub<ISA, T>(z, one);
            mul_p = x86m_select<ISA, T>(ge3, x86m_mul<ISA, T>(mul_p, zm1), mul_p);
            z = x86m_select<ISA, T>(ge3, zm1, z);
        }
        const V tg_small = x86m_div<ISA, T>(x86m_mul<ISA, T>(x86m_tgamma_2to3<ISA, T>(z), mul_p), div_p);

        // [10, hi_fast]: hi+lo Stirling exponentiated in one ldexp(exp(r + lo), k)
        const V y = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(slow, is_small), ten, x);
        V ln_hi, ln_lo;
        x86m_log_hilo<ISA, T>(y, ln_hi, ln_lo);
        const V ym = x86m_sub<ISA, T>(y, x86m_set1<ISA, T, V>(T(0.5)));
        const V p_hi = x86m_mul<ISA, T>(ym, ln_hi);
        const V p_lo = x86m_fmadd<ISA, T>(ym, ln_lo, x86m_twoprod_err<ISA, T>(ym, ln_hi, p_hi));
        // TwoSum(p_hi, -y)
        const V ny = x86m_neg<ISA, T>(y);
        const V s = x86m_add<ISA, T>(p_hi, ny);
        const V v = x86m_sub<ISA, T>(s, p_hi);
        const V e_s = x86m_add<ISA, T>(x86m_sub<ISA, T>(p_hi, x86m_sub<ISA, T>(s, v)), x86m_sub<ISA, T>(ny, v));
        const V ltail = x86m_add<ISA, T>(x86m_add<ISA, T>(p_lo, e_s), x86m_stirling_poly<ISA, T>(y));
        const V kf = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(s, x86m_set1<ISA, T, V>(log2e)));
        V r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_hi), s);
        r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_lo), r);
        r = x86m_add<ISA, T>(r, ltail);
        const V ep = x86m_mul<ISA, T>(x86m_set1<ISA, T, V>(sqrt_2pi),
            x86m_add<ISA, T>(one, x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r))));
        const V tg_big = x86m_ldexp_int<ISA, T, V>(ep, x86m_cvt_fp_to_int<ISA, T, V>(kf));

        const V res = x86m_select<ISA, T>(is_small, tg_small, tg_big);
        return x86m_eval_slow<ISA, T>(x, res, slow, [](T v) raze_always_inline_lambda { return std::tgamma(v); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sinc_pi_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_sinc_pi(x);
    else {
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const V x2 = x86m_mul<ISA, T>(x, x);
        const V small_r = x86m_fnmadd<ISA, T>(x2,
            x86m_fnmadd<ISA, T>(x2, x86m_set1<ISA, T, V>(T(1.0 / 120.0)), x86m_set1<ISA, T, V>(T(1.0 / 6.0))), one);
        const V xs = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, x86m_zero<ISA, T, V>()), one, x);
        V res = x86m_div<ISA, T>(sin_<ISA, T, Fast>(x86_tag{}, xs), xs);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(a, x86m_set1<ISA, T, V>(ps<T> ? T(1e-3f) : T(1e-4))), small_r, res);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(a), x86m_zero<ISA, T, V>(), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V powm1_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_powm1(x, y);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V one = x86m_set1<ISA, T, V>(T(1));
        const auto bad = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_cmp_le<ISA, T>(x, zero), x86m_is_not_finite<ISA, T>(x)),
            x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(y, zero), x86m_is_not_finite<ISA, T>(y)));
        const V xs = x86m_select<ISA, T>(bad, one, x);
        const V ys = x86m_select<ISA, T>(bad, one, y);
        const V t = x86m_mul<ISA, T>(ys, log_<ISA, T>(x86_tag{}, xs));
        const V r_small = expm1_<ISA, T>(x86_tag{}, t);
        const V r_big = x86m_sub<ISA, T>(pow_<ISA, T>(x86_tag{}, xs, ys), one);
        const V res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x86m_abs<ISA, T>(t), x86m_set1<ISA, T, V>(T(0.5))), r_small, r_big);
        return x86m_eval_slow_bin<ISA, T>(x, y, res, bad, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_powm1(a, b); });
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V log1pmx_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_log1pmx(x);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V s = x86m_div<ISA, T>(x, x86m_add<ISA, T>(two, x));
        // log(1+x) - x = (2s - x) + s^3*P(s^2) = -x^2/(2+x) + s^3*P(s^2)
        const V small_r = x86m_add<ISA, T>(x86m_neg<ISA, T>(x86m_mul<ISA, T>(x, s)), x86m_log_poly_tail<ISA, T>(s));
        const V large_r = x86m_sub<ISA, T>(log1p_<ISA, T>(x86_tag{}, x), x);
        V res = x86m_select<ISA, T>(x86m_cmp_le<ISA, T>(x86m_abs<ISA, T>(x), x86m_set1<ISA, T, V>(T(0.35))), small_r, large_r);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, zero), zero, res);
        res = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(x), x86m_set1<ISA, T, V>(-std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(T(-1))), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sqrt1pm1_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_sqrt1pm1(x);
    else {
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V root = x86m_sqrt<ISA, T>(x86m_add<ISA, T>(one, x));
        const V small_r = x86m_div<ISA, T>(x, x86m_add<ISA, T>(root, one));
        const V big_r = x86m_sub<ISA, T>(root, one);
        V res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x86m_abs<ISA, T>(x), x86m_set1<ISA, T, V>(T(0.75))), small_r, big_r);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, res);
        res = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(x), x, res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(T(-1))), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV>
raze_nodiscard raze_always_inline V ipow_(x86_tag, V x, IV n) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_ipow(x, n);
    else {
        using I = x86m_int_t<T>;
        constexpr sizetype N = sizeof(V) / sizeof(T);
        alignas(sizeof(V)) T bx[N], br[N];
        alignas(sizeof(V)) I bn[N];
        store_(x86_tag{}, bx, x, aligned_policy{});
        store_(x86_tag{}, bn, n, aligned_policy{});
        for (sizetype i = 0; i < N; ++i) br[i] = cpu_scalar_ipow(bx[i], bn[i]);
        return load_<ISA, V>(x86_tag{}, br, aligned_policy{});
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V x86m_rem_impl(V x, V y, bool nearest_mode) noexcept {
    constexpr T max_q = ps<T> ? T(0x1.0p23f) : T(0x1.0p52);
    constexpr T min_norm = ps<T> ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    const V zero = x86m_zero<ISA, T, V>();
    const auto bad_xy = x86m_mask_or<ISA, T, V>(
        x86m_mask_or<ISA, T, V>(x86m_is_not_finite<ISA, T>(x), x86m_is_not_finite<ISA, T>(y)),
        x86m_mask_or<ISA, T, V>(x86m_cmp_lt<ISA, T>(x86m_abs<ISA, T>(x), x86m_set1<ISA, T, V>(min_norm)),
            x86m_cmp_lt<ISA, T>(x86m_abs<ISA, T>(y), x86m_set1<ISA, T, V>(min_norm))));
    const V ys = x86m_select<ISA, T>(bad_xy, x86m_set1<ISA, T, V>(T(1)), y);
    const V div = x86m_div<ISA, T>(x, ys);
    const V q = nearest_mode ? x86m_round_nearest<ISA, T>(div) : x86m_trunc<ISA, T>(div);
    const auto slow = x86m_mask_or<ISA, T, V>(bad_xy, x86m_cmp_ge<ISA, T>(x86m_abs<ISA, T>(q), x86m_set1<ISA, T, V>(max_q)));
    const V p = x86m_mul<ISA, T>(q, ys);
    V r = x86m_sub<ISA, T>(x86m_sub<ISA, T>(x, p), x86m_twoprod_err<ISA, T>(q, ys, p));
    r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(r, zero), x86m_or<ISA, T>(zero, x86m_signmask_of<ISA, T>(x)), r);
    if (nearest_mode)
        return x86m_eval_slow_bin<ISA, T>(x, y, r, slow, [](T a, T b) raze_always_inline_lambda { return std::remainder(a, b); });
    return x86m_eval_slow_bin<ISA, T>(x, y, r, slow, [](T a, T b) raze_always_inline_lambda { return std::fmod(a, b); });
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V fmod_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::fmod(x, y);
    else return x86m_rem_impl<ISA, T>(x, y, false);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V remainder_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::remainder(x, y);
    else return x86m_rem_impl<ISA, T>(x, y, true);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V fdim_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::fdim(x, y);
    else {
        const V r = x86m_max<ISA, T>(x86m_sub<ISA, T>(x, y), x86m_zero<ISA, T, V>());
        return x86m_select<ISA, T>(x86m_cmp_unord<ISA, T>(x, y), x86m_add<ISA, T>(x, y), r);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V lerp_(x86_tag, V a, V b, V t) noexcept {
    if constexpr (arithmetic_type<V>) return std::lerp(a, b, t);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V one = x86m_set1<ISA, T, V>(T(1));
        const auto exact_end = x86m_mask_or<ISA, T, V>(
            x86m_mask_and<ISA, T, V>(x86m_cmp_le<ISA, T>(a, zero), x86m_cmp_ge<ISA, T>(b, zero)),
            x86m_mask_and<ISA, T, V>(x86m_cmp_ge<ISA, T>(a, zero), x86m_cmp_le<ISA, T>(b, zero)));
        const V x_lin = x86m_fmadd<ISA, T>(t, b, x86m_fnmadd<ISA, T>(t, a, a));
        const V x_ext = x86m_fmadd<ISA, T>(t, x86m_sub<ISA, T>(b, a), a);
        V r = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(exact_end, x86m_cmp_eq<ISA, T>(t, one)), x_lin, x_ext);
        r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(t, one), b, r);
        r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, b), a, r);
        const auto any_nan = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_is_nan<ISA, T>(a), x86m_is_nan<ISA, T>(b)), x86m_is_nan<ISA, T>(t));
        r = x86m_select<ISA, T>(any_nan, x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), r);
        const auto slow = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_is_not_finite<ISA, T>(a), x86m_is_not_finite<ISA, T>(b)), x86m_is_not_finite<ISA, T>(t));
        if (x86m_any<ISA, T, V>(slow)) [[unlikely]] {
            constexpr sizetype N = sizeof(V) / sizeof(T);
            alignas(sizeof(V)) T ba[N], bb[N], bt[N], br[N];
            store_(x86_tag{}, ba, a, aligned_policy{});
            store_(x86_tag{}, bb, b, aligned_policy{});
            store_(x86_tag{}, bt, t, aligned_policy{});
            store_(x86_tag{}, br, r, aligned_policy{});
            u64 bits = x86m_movemask<ISA, T, V>(slow);
            while (bits != 0) {
                const unsigned idx = static_cast<unsigned>(std::countr_zero(bits));
                bits &= bits - 1;
                br[idx] = std::lerp(ba[idx], bb[idx], bt[idx]);
            }
            return load_<ISA, V>(x86_tag{}, br, aligned_policy{});
        }
        return r;
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V midpoint_(x86_tag, V a, V b) noexcept {
    if constexpr (arithmetic_type<V>) return std::midpoint(a, b);
    else if constexpr (std::floating_point<T>) {
        constexpr T lo = std::numeric_limits<T>::min() * T(2);
        constexpr T hi = std::numeric_limits<T>::max() / T(2);
        const V half = x86m_set1<ISA, T, V>(T(0.5));
        const V aa = x86m_abs<ISA, T>(a), ab = x86m_abs<ISA, T>(b);
        const auto safe_sum = x86m_mask_and<ISA, T, V>(x86m_cmp_le<ISA, T>(aa, x86m_set1<ISA, T, V>(hi)),
            x86m_cmp_le<ISA, T>(ab, x86m_set1<ISA, T, V>(hi)));
        const V r_simple = x86m_mul<ISA, T>(x86m_add<ISA, T>(a, b), half);
        const V r_ha = x86m_fmadd<ISA, T>(half, b, x86m_mul<ISA, T>(half, a));
        const auto a_tiny = x86m_cmp_lt<ISA, T>(aa, x86m_set1<ISA, T, V>(lo));
        const auto b_tiny = x86m_cmp_lt<ISA, T>(ab, x86m_set1<ISA, T, V>(lo));
        V r = x86m_select<ISA, T>(safe_sum, r_simple, r_ha);
        r = x86m_select<ISA, T>(a_tiny, x86m_fmadd<ISA, T>(half, b, a), r);
        r = x86m_select<ISA, T>(b_tiny, x86m_fmadd<ISA, T>(half, a, b), r);
        r = x86m_select<ISA, T>(x86m_mask_and<ISA, T, V>(a_tiny, b_tiny), r_simple, r);
        return x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, b), a, r);
    }
    else {
        const V xr = bit_xor_<ISA, T>(x86_tag{}, a, b);
        const V floor_avg = add_<ISA, T>(x86_tag{}, bit_and_<ISA, T>(x86_tag{}, a, b), right_shift_<ISA, T>(x86_tag{}, xr, 1u));
        const V odd = bit_and_<ISA, T>(x86_tag{}, xr, broadcast_<ISA, V>(x86_tag{}, T(1)));
        return add_<ISA, T>(x86_tag{}, floor_avg, select_<ISA, T>(x86_tag{}, odd, greater_<ISA, T>(x86_tag{}, a, b)));
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sign_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_sign(x);
    else if constexpr (std::floating_point<T>) {
        const V zero = x86m_zero<ISA, T, V>();
        const V one = x86m_set1<ISA, T, V>(T(1));
        V r = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(x, zero), one, x86m_neg<ISA, T>(one));
        r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, zero), x, r);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, r);
    }
    else if constexpr (std::is_unsigned_v<T>)
        return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, T(1)), greater_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, T(0))));
    else {
        const V zero = broadcast_<ISA, V>(x86_tag{}, T(0));
        const V pos = select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, T(1)), greater_<ISA, T>(x86_tag{}, x, zero));
        return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, T(-1)), pos, less_<ISA, T>(x86_tag{}, x, zero));
    }
}

#define RAZE_X86_MATH_MASK_SP_UF(NAME)                                                                        \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}
#define RAZE_X86_MATH_MASK_SP_U(NAME)                                                                         \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), mask);                                      \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), src, mask);                                 \
}
#define RAZE_X86_MATH_MASK_SP_B(NAME)                                                                         \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, M mask) noexcept {                                \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y), mask);                                   \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, M mask, V src) noexcept {                         \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y), src, mask);                              \
}

RAZE_X86_MATH_MASK_SP_UF(erf_)
RAZE_X86_MATH_MASK_SP_UF(erfc_)
RAZE_X86_MATH_MASK_SP_UF(sinc_pi_)
RAZE_X86_MATH_MASK_SP_U(lgamma_)
RAZE_X86_MATH_MASK_SP_U(tgamma_)
RAZE_X86_MATH_MASK_SP_U(log1pmx_)
RAZE_X86_MATH_MASK_SP_U(sqrt1pm1_)
RAZE_X86_MATH_MASK_SP_B(fmod_)
RAZE_X86_MATH_MASK_SP_B(remainder_)
RAZE_X86_MATH_MASK_SP_B(fdim_)
RAZE_X86_MATH_MASK_SP_B(powm1_)

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ipow_(x86_tag, V x, IV n, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, ipow_<ISA, T>(x86_tag{}, x, n), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ipow_(x86_tag, V x, IV n, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, ipow_<ISA, T>(x86_tag{}, x, n), src, mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V lerp_(x86_tag, V a, V b, V t, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, lerp_<ISA, T>(x86_tag{}, a, b, t), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V lerp_(x86_tag, V a, V b, V t, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, lerp_<ISA, T>(x86_tag{}, a, b, t), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(x86_tag, V a, V b, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, midpoint_<ISA, T>(x86_tag{}, a, b), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(x86_tag, V a, V b, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, midpoint_<ISA, T>(x86_tag{}, a, b), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sign_(x86_tag, V x, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, sign_<ISA, T>(x86_tag{}, x), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sign_(x86_tag, V x, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, sign_<ISA, T>(x86_tag{}, x), src, mask);
}

#undef RAZE_X86_MATH_MASK_SP_UF
#undef RAZE_X86_MATH_MASK_SP_U
#undef RAZE_X86_MATH_MASK_SP_B

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
