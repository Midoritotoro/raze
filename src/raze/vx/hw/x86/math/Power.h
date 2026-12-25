#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_POWER_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_POWER_H_
#include <src/raze/vx/hw/x86/math/Exp.h>
#include <src/raze/vx/hw/x86/math/Log.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V cbrt_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::cbrt(x);
    else {
        constexpr T sub_scale = ps<T> ? T(16777216.0f) : T(18014398509481984.0);
        constexpr T sub_inv = ps<T> ? T(0.00390625f) : T(0.000003814697265625);
        constexpr T min_norm = ps<T> ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
        constexpr T big_lim = ps<T> ? T(0x1p120f) : T(0x1p1016);
        constexpr T big_scale = ps<T> ? T(0x1p-24f) : T(0x1p-54);
        constexpr T big_inv = ps<T> ? T(256.0f) : T(262144.0);

        const V zero = x86m_zero<ISA, T, V>();
        const V two = x86m_set1<ISA, T, V>(T(2));
        const V a0 = x86m_abs<ISA, T>(x);
        V a = a0;
        if constexpr (!Fast) {
            const auto is_sub = x86m_cmp_lt<ISA, T>(a0, x86m_set1<ISA, T, V>(min_norm));
            const auto is_big = x86m_cmp_gt<ISA, T>(a0, x86m_set1<ISA, T, V>(big_lim));
            a = x86m_select<ISA, T>(is_sub, x86m_mul<ISA, T>(a0, x86m_set1<ISA, T, V>(sub_scale)), a0);
            a = x86m_select<ISA, T>(is_big, x86m_mul<ISA, T>(a0, x86m_set1<ISA, T, V>(big_scale)), a);
        }

        V y;
        if constexpr (ps<T>) {
            const auto ai = as<x86m_ivec_t<sizeof(V)>>(a);
            const auto q = x86m_cvt_fp_to_int<ISA, T, V>(x86m_mul<ISA, T>(x86m_cvt_int_to_fp<ISA, T, V>(ai), x86m_set1<ISA, T, V>(T(1.0 / 3.0))));
            y = as<V>(x86m_iadd<ISA, T, V>(q, x86m_set1_i<ISA, T, V>(0x2a517d47)));
        }
        else {
            alignas(sizeof(V)) T buf[sizeof(V) / 8];
            store_(x86_tag{}, buf, a, aligned_policy{});
            for (sizetype i = 0; i < sizeof(V) / 8; ++i)
                buf[i] = math::bit_cast<T>(0x2a9f7893e6b00000ull + math::bit_cast<u64>(buf[i]) / 3ull);
            y = load_<ISA, V>(x86_tag{}, buf, aligned_policy{});
        }

        auto halley = [&](V yn) raze_always_inline_lambda {
            const V y3 = x86m_mul<ISA, T>(x86m_mul<ISA, T>(yn, yn), yn);
            return x86m_mul<ISA, T>(yn, x86m_div<ISA, T>(
                x86m_fmadd<ISA, T>(two, a, y3),
                x86m_fmadd<ISA, T>(two, y3, a)));
        };
        y = halley(y);
        y = halley(y);
        if constexpr (pd<T>) y = halley(y);

        if constexpr (Fast) return x86m_or<ISA, T>(y, x86m_signmask_of<ISA, T>(x));
        const auto is_sub = x86m_cmp_lt<ISA, T>(a0, x86m_set1<ISA, T, V>(min_norm));
        const auto is_big = x86m_cmp_gt<ISA, T>(a0, x86m_set1<ISA, T, V>(big_lim));
        V res = x86m_select<ISA, T>(is_sub, x86m_mul<ISA, T>(y, x86m_set1<ISA, T, V>(sub_inv)), y);
        res = x86m_select<ISA, T>(is_big, x86m_mul<ISA, T>(y, x86m_set1<ISA, T, V>(big_inv)), res);
        const auto special = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(a0, zero), x86m_is_not_finite<ISA, T>(a0));
        res = x86m_select<ISA, T>(special, a0, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::hypot(x, y);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V inf = x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity());
        const V a = x86m_abs<ISA, T>(x);
        const V b = x86m_abs<ISA, T>(y);
        const V m = x86m_max<ISA, T>(a, b);
        const V n = x86m_min<ISA, T>(a, b);
        const auto m_bad = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(m, zero), x86m_is_not_finite<ISA, T>(m));
        const V m_safe = x86m_select<ISA, T>(m_bad, x86m_set1<ISA, T, V>(T(1)), m);
        x86m_ivec_t<sizeof(V)> e;
        (void)x86m_normalize_pos<ISA, T>(m_safe, e);
        const auto neg_e = x86m_isub<ISA, T, V>(as<x86m_ivec_t<sizeof(V)>>(zero), e);
        const V ms = x86m_ldexp_int<ISA, T, V>(m_safe, neg_e);
        const V ns = x86m_ldexp_int<ISA, T, V>(n, neg_e);
        V res = x86m_ldexp_int<ISA, T, V>(x86m_sqrt<ISA, T>(x86m_fmadd<ISA, T>(ms, ms, x86m_mul<ISA, T>(ns, ns))), e);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(m, zero), zero, res);
        res = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(x86m_is_nan<ISA, T>(a), x86m_is_nan<ISA, T>(b)), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(x86m_is_inf<ISA, T>(a), x86m_is_inf<ISA, T>(b)), inf, res);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y, V z) noexcept {
    if constexpr (arithmetic_type<V>) return std::hypot(x, y, z);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V inf = x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity());
        const V a = x86m_abs<ISA, T>(x);
        const V b = x86m_abs<ISA, T>(y);
        const V c = x86m_abs<ISA, T>(z);
        const V m = x86m_max<ISA, T>(x86m_max<ISA, T>(a, b), c);
        const auto m_bad = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(m, zero), x86m_is_not_finite<ISA, T>(m));
        const V m_safe = x86m_select<ISA, T>(m_bad, x86m_set1<ISA, T, V>(T(1)), m);
        x86m_ivec_t<sizeof(V)> e;
        (void)x86m_normalize_pos<ISA, T>(m_safe, e);
        const auto neg_e = x86m_isub<ISA, T, V>(as<x86m_ivec_t<sizeof(V)>>(zero), e);
        const V as_ = x86m_ldexp_int<ISA, T, V>(a, neg_e);
        const V bs_ = x86m_ldexp_int<ISA, T, V>(b, neg_e);
        const V cs_ = x86m_ldexp_int<ISA, T, V>(c, neg_e);
        const V sum = x86m_fmadd<ISA, T>(as_, as_, x86m_fmadd<ISA, T>(bs_, bs_, x86m_mul<ISA, T>(cs_, cs_)));
        V res = x86m_ldexp_int<ISA, T, V>(x86m_sqrt<ISA, T>(sum), e);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(m, zero), zero, res);
        res = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(x86m_mask_or<ISA, T, V>(x86m_is_nan<ISA, T>(a), x86m_is_nan<ISA, T>(b)), x86m_is_nan<ISA, T>(c)), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(x86m_mask_or<ISA, T, V>(x86m_is_inf<ISA, T>(a), x86m_is_inf<ISA, T>(b)), x86m_is_inf<ISA, T>(c)), inf, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V pow_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::pow(x, y);
    else {
        if constexpr (Fast) return exp2_<ISA, T, true>(x86_tag{}, x86m_mul<ISA, T>(y, log2_<ISA, T, true>(x86_tag{}, x)));
        const V zero = x86m_zero<ISA, T, V>();
        const auto bad_x = x86m_mask_or<ISA, T, V>(
            x86m_mask_or<ISA, T, V>(x86m_cmp_le<ISA, T>(x, zero), x86m_cmp_eq<ISA, T>(x, x86m_set1<ISA, T, V>(T(1)))),
            x86m_is_not_finite<ISA, T>(x));
        const auto bad_y = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(y, zero), x86m_is_not_finite<ISA, T>(y));
        const auto slow = x86m_mask_or<ISA, T, V>(bad_x, bad_y);
        const V x_safe = x86m_select<ISA, T>(bad_x, x86m_set1<ISA, T, V>(T(1)), x);
        const V y_safe = x86m_select<ISA, T>(bad_y, x86m_set1<ISA, T, V>(T(1)), y);

        V ef, log_m;
        x86m_log_core<ISA, T, false>(x_safe, ef, log_m);
        constexpr T log2e_hi = ps<T> ? T(0x1.714000p+0f) : T(0x1.71547652b8000p+0);
        constexpr T log2e_lo = ps<T> ? T(0x1.47652cp-12f) : T(0x1.7f0bbbe87fed0p-43);
        const V lm_hi = x86m_mul<ISA, T>(log_m, x86m_set1<ISA, T, V>(log2e_hi));
        const V lm_lo = x86m_mul<ISA, T>(log_m, x86m_set1<ISA, T, V>(log2e_lo));
        const V l_hi = x86m_add<ISA, T>(ef, lm_hi);
        const V l_lo = x86m_add<ISA, T>(x86m_sub<ISA, T>(lm_hi, x86m_sub<ISA, T>(l_hi, ef)), lm_lo);
        const V p_hi = x86m_mul<ISA, T>(y_safe, l_hi);
        const V p_lo = x86m_fmadd<ISA, T>(y_safe, l_lo, x86m_twoprod_err<ISA, T>(y_safe, l_hi, p_hi));

        constexpr T ln2 = ps<T> ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
        constexpr T ovf = ps<T> ? T(128.0f) : T(1024.0);
        constexpr T udf = ps<T> ? T(-150.0f) : T(-1075.0);
        const V pc = x86m_min<ISA, T>(x86m_max<ISA, T>(p_hi, x86m_set1<ISA, T, V>(udf)), x86m_set1<ISA, T, V>(ovf));
        const V kf = x86m_round_nearest<ISA, T>(pc);
        const V r = x86m_mul<ISA, T>(x86m_add<ISA, T>(x86m_sub<ISA, T>(pc, kf), p_lo), x86m_set1<ISA, T, V>(ln2));
        V res = x86m_ldexp_int<ISA, T, V>(x86m_add<ISA, T>(x86m_set1<ISA, T, V>(T(1)), x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r))), x86m_cvt_fp_to_int<ISA, T, V>(kf));
        res = x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(p_hi, x86m_set1<ISA, T, V>(ovf)), x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_le<ISA, T>(p_hi, x86m_set1<ISA, T, V>(udf)), zero, res);
        return x86m_eval_slow_bin<ISA, T>(x, y, res, slow, [](T vx, T vy) raze_always_inline_lambda { return std::pow(vx, vy); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V cbrt_(x86_tag, V x, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, cbrt_<ISA, T, Fast>(x86_tag{}, x), mask);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V cbrt_(x86_tag, V x, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, cbrt_<ISA, T, Fast>(x86_tag{}, x), src, mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, hypot_<ISA, T>(x86_tag{}, x, y), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, hypot_<ISA, T>(x86_tag{}, x, y), src, mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y, V z, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, hypot_<ISA, T>(x86_tag{}, x, y, z), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V hypot_(x86_tag, V x, V y, V z, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, hypot_<ISA, T>(x86_tag{}, x, y, z), src, mask);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V pow_(x86_tag, V x, V y, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, pow_<ISA, T, Fast>(x86_tag{}, x, y), mask);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V pow_(x86_tag, V x, V y, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, pow_<ISA, T, Fast>(x86_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
