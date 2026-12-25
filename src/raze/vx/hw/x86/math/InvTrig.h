#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_INVTRIG_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_INVTRIG_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_atan_poly(V z) noexcept {
    const V z2 = x86m_mul<ISA, T>(z, z);
    const V z3 = x86m_mul<ISA, T>(z2, z);
    if constexpr (ps<T>) {
        const V p = x86m_horner<ISA, T, V>(z2,
            T(-0x1.555556p-2f), T(0x1.99999ap-3f), T(-0x1.24924ap-3f), T(0x1.c71c72p-4f),
            T(-0x1.745d18p-4f), T(0x1.3b13b2p-4f), T(-0x1.111112p-4f), T(0x1.e1e1e2p-5f));
        return x86m_fmadd<ISA, T>(p, z3, z);
    }
    else {
        const V p = x86m_horner<ISA, T, V>(z2,
            T(-0x1.5555555555555p-2), T(0x1.999999999999ap-3), T(-0x1.2492492492492p-3),
            T(0x1.c71c71c71c71cp-4), T(-0x1.745d1745d1746p-4), T(0x1.3b13b13b13b14p-4),
            T(-0x1.1111111111111p-4), T(0x1.e1e1e1e1e1e1ep-5), T(-0x1.af286bca1af28p-5),
            T(0x1.8618618618618p-5), T(-0x1.642c8590b2164p-5), T(0x1.47ae147ae147bp-5),
            T(-0x1.2f684bda12f68p-5), T(0x1.1a7b9611a7b96p-5), T(-0x1.0842108421084p-5),
            T(0x1.f07c1f07c1f08p-6), T(-0x1.d41d41d41d41dp-6), T(0x1.bacf914c1bad0p-6),
            T(-0x1.a41a41a41a41ap-6), T(0x1.8f9c18f9c18fap-6));
        return x86m_fmadd<ISA, T>(p, z3, z);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_asin_poly(V s, V z) noexcept {
    const V sz = x86m_mul<ISA, T>(s, z);
    if constexpr (ps<T>) {
        const V p = x86m_horner<ISA, T, V>(z,
            T(0x1.555556p-3f), T(0x1.333334p-4f), T(0x1.6db6dcp-5f),
            T(0x1.f1c71cp-6f), T(0x1.6e8ba2p-6f), T(0x1.1c4ec4p-6f),
            T(0x1.c9999ap-7f), T(0x1.7a8788p-7f), T(0x1.3fde50p-7f),
            T(0x1.12ef3cp-7f), T(0x1.df3bd4p-8f));
        return x86m_fmadd<ISA, T>(p, sz, s);
    }
    else {
        const V z2 = x86m_mul<ISA, T>(z, z);
        const V p_even = x86m_horner<ISA, T, V>(z2,
            T(0x1.5555555555555p-3), T(0x1.6db6db6db6db7p-5), T(0x1.6e8ba2e8ba2e9p-6),
            T(0x1.c99999999999ap-7), T(0x1.3fde50d79435ep-7), T(0x1.df3bd37a6f4dfp-8),
            T(0x1.782dda12f684cp-8), T(0x1.31683bdef7bdfp-8), T(0x1.fcaf8fb6db6dbp-9),
            T(0x1.b026f57b13b14p-9), T(0x1.750de64d7d05fp-9), T(0x1.464c0950f7d47p-9));
        const V p_odd = x86m_horner<ISA, T, V>(z2,
            T(0x1.3333333333333p-4), T(0x1.f1c71c71c71c7p-6), T(0x1.1c4ec4ec4ec4fp-6),
            T(0x1.7a87878787878p-7), T(0x1.12ef3cf3cf3cfp-7), T(0x1.a6863d70a3d71p-8),
            T(0x1.51ba308d3dcb1p-8), T(0x1.15ee9d45d1746p-8), T(0x1.d3d2a8e0dd67dp-9),
            T(0x1.90cb77f60c7cep-9), T(0x1.5c5f56efaaaabp-9), T(0x1.3275586c5f2f0p-9));
        return x86m_fmadd<ISA, T>(x86m_fmadd<ISA, T>(p_odd, z, p_even), sz, s);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V atan_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::atan(x);
    else {
        constexpr T tan_pi8 = ps<T> ? T(0.41421356f) : T(0.4142135623730950488);
        constexpr T tan_3pi8 = ps<T> ? T(2.41421356f) : T(2.4142135623730950488);
        constexpr T pio4 = ps<T> ? T(0x1.921fb6p-1f) : T(0x1.921fb54442d18p-1);
        constexpr T pio2 = ps<T> ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);

        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const auto m_mid = x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(tan_pi8));
        const auto m_big = x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(tan_3pi8));

        V z = x86m_select<ISA, T>(m_mid, x86m_div<ISA, T>(x86m_sub<ISA, T>(a, one), x86m_add<ISA, T>(a, one)), a);
        V offset = x86m_select<ISA, T>(m_mid, x86m_set1<ISA, T, V>(pio4), x86m_zero<ISA, T, V>());
        z = x86m_select<ISA, T>(m_big, x86m_neg<ISA, T>(x86m_div<ISA, T>(one, a)), z);
        offset = x86m_select<ISA, T>(m_big, x86m_set1<ISA, T, V>(pio2), offset);

        V res = x86m_add<ISA, T>(offset, x86m_atan_poly<ISA, T>(z));
        if constexpr (Fast) return x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        res = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(a), x86m_set1<ISA, T, V>(pio2), res);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(a, x86m_zero<ISA, T, V>()), a, res);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V atan2_(x86_tag, V y, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::atan2(y, x);
    else {
        constexpr T pio2 = ps<T> ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
        constexpr T pi = ps<T> ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);

        const V zero = x86m_zero<ISA, T, V>();
        const V ay = x86m_abs<ISA, T>(y);
        const V ax = x86m_abs<ISA, T>(x);
        const auto swap = x86m_cmp_gt<ISA, T>(ay, ax);
        V r = atan_<ISA, T, Fast>(x86_tag{}, x86m_div<ISA, T>(x86m_select<ISA, T>(swap, ax, ay), x86m_select<ISA, T>(swap, ay, ax)));
        r = x86m_select<ISA, T>(swap, x86m_sub<ISA, T>(x86m_set1<ISA, T, V>(pio2), r), r);
        r = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, zero), x86m_sub<ISA, T>(x86m_set1<ISA, T, V>(pi), r), r);
        r = x86m_or<ISA, T>(r, x86m_signmask_of<ISA, T>(y));
        if constexpr (Fast) return r;

        const auto z_m = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(x, zero), x86m_cmp_eq<ISA, T>(y, zero));
        const auto nf_m = x86m_mask_or<ISA, T, V>(x86m_is_not_finite<ISA, T>(x), x86m_is_not_finite<ISA, T>(y));
        return x86m_eval_slow_bin<ISA, T>(y, x, r, x86m_mask_or<ISA, T, V>(z_m, nf_m),
            [](T vy, T vx) raze_always_inline_lambda { return std::atan2(vy, vx); });
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V asin_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::asin(x);
    else {
        constexpr T pio2 = ps<T> ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const auto big = x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(T(0.5)));
        const V z = x86m_select<ISA, T>(big, x86m_mul<ISA, T>(x86m_set1<ISA, T, V>(T(0.5)), x86m_sub<ISA, T>(one, a)), x86m_mul<ISA, T>(a, a));
        const V p = x86m_asin_poly<ISA, T>(x86m_select<ISA, T>(big, x86m_sqrt<ISA, T>(z), a), z);
        V res = x86m_select<ISA, T>(big, x86m_fnmadd<ISA, T>(x86m_set1<ISA, T, V>(T(2)), p, x86m_set1<ISA, T, V>(pio2)), p);
        res = x86m_or<ISA, T>(res, x86m_signmask_of<ISA, T>(x));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, one), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V acos_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::acos(x);
    else {
        constexpr T pio2 = ps<T> ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
        constexpr T pi = ps<T> ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
        const V one = x86m_set1<ISA, T, V>(T(1));
        const V a = x86m_abs<ISA, T>(x);
        const auto big = x86m_cmp_gt<ISA, T>(a, x86m_set1<ISA, T, V>(T(0.5)));
        const V z = x86m_select<ISA, T>(big, x86m_mul<ISA, T>(x86m_set1<ISA, T, V>(T(0.5)), x86m_sub<ISA, T>(one, a)), x86m_mul<ISA, T>(a, a));
        const V p = x86m_asin_poly<ISA, T>(x86m_select<ISA, T>(big, x86m_sqrt<ISA, T>(z), a), z);
        const V r_small = x86m_sub<ISA, T>(x86m_set1<ISA, T, V>(pio2), x86m_or<ISA, T>(p, x86m_signmask_of<ISA, T>(x)));
        const V two_p = x86m_add<ISA, T>(p, p);
        const V r_big = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_zero<ISA, T, V>()),
            x86m_sub<ISA, T>(x86m_set1<ISA, T, V>(pi), two_p), two_p);
        V res = x86m_select<ISA, T>(big, r_big, r_small);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(a, one), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

#define RAZE_X86_MATH_MASK_ITRIG_U(NAME)                                                                      \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}

RAZE_X86_MATH_MASK_ITRIG_U(asin_)
RAZE_X86_MATH_MASK_ITRIG_U(acos_)
RAZE_X86_MATH_MASK_ITRIG_U(atan_)

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V atan2_(x86_tag, V y, V x, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, atan2_<ISA, T, Fast>(x86_tag{}, y, x), mask);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V atan2_(x86_tag, V y, V x, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, atan2_<ISA, T, Fast>(x86_tag{}, y, x), src, mask);
}

#undef RAZE_X86_MATH_MASK_ITRIG_U

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
