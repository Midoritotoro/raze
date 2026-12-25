#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_EXP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_EXP_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_exp_poly_tail(V r) noexcept {
    const V r2 = x86m_mul<ISA, T>(r, r);
    if constexpr (ps<T>) {
        const V p = x86m_horner<ISA, T, V>(r,
            T(0x1.000000p-1f), T(0x1.555556p-3f), T(0x1.5554ecp-5f),
            T(0x1.1112e2p-7f), T(0x1.6c16b8p-10f), T(0x1.a01a02p-13f));
        return x86m_mul<ISA, T>(r2, p);
    }
    else {
        const V p = x86m_horner<ISA, T, V>(r,
            T(0x1.0000000000000p-1), T(0x1.5555555555555p-3), T(0x1.5555555555555p-5),
            T(0x1.1111111111111p-7), T(0x1.6c16c16c16c17p-10), T(0x1.a01a01a01a01ap-13),
            T(0x1.a01a01a01a01ap-16), T(0x1.71de3a556c734p-19), T(0x1.27e4fb7789f5cp-22),
            T(0x1.ae64567f544e4p-26), T(0x1.1eed8eff8d898p-29), T(0x1.6124613a86d09p-33),
            T(0x1.93974a8c07c9dp-37));
        return x86m_mul<ISA, T>(r2, p);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V exp_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::exp(x);
    else {
        constexpr T log2e = ps<T> ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
        constexpr T ln2_hi = ps<T> ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
        constexpr T ln2_lo = ps<T> ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
        constexpr T ovf = ps<T> ? T(88.722839355f) : T(709.78271289338397);
        constexpr T udf = ps<T> ? T(-103.972076416f) : T(-745.13321910194122);

        const V xc = Fast ? x : x86m_min<ISA, T>(x86m_max<ISA, T>(x, x86m_set1<ISA, T, V>(udf - T(1))), x86m_set1<ISA, T, V>(ovf + T(1)));
        const V kf = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(xc, x86m_set1<ISA, T, V>(log2e)));
        V r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_hi), xc);
        r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_lo), r);
        const V p = x86m_add<ISA, T>(x86m_set1<ISA, T, V>(T(1)), x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r)));
        V res = x86m_ldexp_int<ISA, T, V>(p, x86m_cvt_fp_to_int<ISA, T, V>(kf));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(ovf)),
            x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(udf)),
            x86m_zero<ISA, T, V>(), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V exp2_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::exp2(x);
    else {
        constexpr T ln2 = ps<T> ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
        constexpr T ovf = ps<T> ? T(128.0f) : T(1024.0);
        constexpr T udf = ps<T> ? T(-150.0f) : T(-1075.0);

        const V xc = Fast ? x : x86m_min<ISA, T>(x86m_max<ISA, T>(x, x86m_set1<ISA, T, V>(udf)), x86m_set1<ISA, T, V>(ovf));
        const V kf = x86m_round_nearest<ISA, T>(xc);
        const V r = x86m_mul<ISA, T>(x86m_sub<ISA, T>(xc, kf), x86m_set1<ISA, T, V>(ln2));
        const V p = x86m_add<ISA, T>(x86m_set1<ISA, T, V>(T(1)), x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r)));
        V res = x86m_ldexp_int<ISA, T, V>(p, x86m_cvt_fp_to_int<ISA, T, V>(kf));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_ge<ISA, T>(x, x86m_set1<ISA, T, V>(ovf)),
            x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_le<ISA, T>(x, x86m_set1<ISA, T, V>(udf)),
            x86m_zero<ISA, T, V>(), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V expm1_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::expm1(x);
    else {
        constexpr T log2e = ps<T> ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
        constexpr T ln2_hi = ps<T> ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
        constexpr T ln2_lo = ps<T> ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
        constexpr T ovf = ps<T> ? T(88.722839355f) : T(709.78271289338397);
        constexpr T udf = ps<T> ? T(-18.0f) : T(-38.0);

        const V xc = Fast ? x : x86m_min<ISA, T>(x86m_max<ISA, T>(x, x86m_set1<ISA, T, V>(udf - T(1))), x86m_set1<ISA, T, V>(ovf + T(1)));
        const V kf = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(xc, x86m_set1<ISA, T, V>(log2e)));
        V r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_hi), xc);
        r = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(ln2_lo), r);
        const V q = x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r));
        const V s = x86m_ldexp_int<ISA, T, V>(x86m_set1<ISA, T, V>(T(1)), x86m_cvt_fp_to_int<ISA, T, V>(kf));
        V res = x86m_fmadd<ISA, T>(s, q, x86m_sub<ISA, T>(s, x86m_set1<ISA, T, V>(T(1))));
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(kf, x86m_zero<ISA, T, V>()), q, res);
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(ovf)),
            x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(udf)),
            x86m_set1<ISA, T, V>(T(-1)), res);
        res = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, x86m_zero<ISA, T, V>()), x, res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V exp10_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_exp10(x);
    else {
        constexpr T log2_10 = ps<T> ? T(0x1.a934f0p+1f) : T(0x1.a934f0979a371p+1);
        constexpr T l10_2_hi = ps<T> ? T(0x1.344000p-2f) : T(0x1.3441350000000p-2);
        constexpr T l10_2_lo = ps<T> ? T(0x1.3509f8p-18f) : T(0x1.3ef3fde623e25p-31);
        constexpr T ln10_hi = ps<T> ? T(0x1.268000p+1f) : T(0x1.26bb1b8000000p+1);
        constexpr T ln10_lo = ps<T> ? T(0x1.d8dddap-10f) : T(0x1.daaa8ac16ea57p-26);
        constexpr T ovf = ps<T> ? T(38.531841f) : T(308.2547155599167);
        constexpr T udf = ps<T> ? T(-45.154499f) : T(-323.6072453387798);

        const V xc = Fast ? x : x86m_min<ISA, T>(x86m_max<ISA, T>(x, x86m_set1<ISA, T, V>(udf - T(1))), x86m_set1<ISA, T, V>(ovf + T(1)));
        const V kf = x86m_round_nearest<ISA, T>(x86m_mul<ISA, T>(xc, x86m_set1<ISA, T, V>(log2_10)));
        V f = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(l10_2_hi), xc);
        f = x86m_fnmadd<ISA, T>(kf, x86m_set1<ISA, T, V>(l10_2_lo), f);
        const V r = x86m_fmadd<ISA, T>(f, x86m_set1<ISA, T, V>(ln10_lo), x86m_mul<ISA, T>(f, x86m_set1<ISA, T, V>(ln10_hi)));
        const V p = x86m_add<ISA, T>(x86m_set1<ISA, T, V>(T(1)), x86m_add<ISA, T>(r, x86m_exp_poly_tail<ISA, T>(r)));
        V res = x86m_ldexp_int<ISA, T, V>(p, x86m_cvt_fp_to_int<ISA, T, V>(kf));
        if constexpr (Fast) return res;
        res = x86m_select<ISA, T>(x86m_cmp_gt<ISA, T>(x, x86m_set1<ISA, T, V>(ovf)),
            x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()), res);
        res = x86m_select<ISA, T>(x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(udf)),
            x86m_zero<ISA, T, V>(), res);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, res);
    }
}

#define RAZE_X86_MATH_MASK_EXP(NAME)                                                                          \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T, Fast>(x86_tag{}, x), src, mask);                           \
}

RAZE_X86_MATH_MASK_EXP(exp_)
RAZE_X86_MATH_MASK_EXP(exp2_)
RAZE_X86_MATH_MASK_EXP(exp10_)
RAZE_X86_MATH_MASK_EXP(expm1_)

#undef RAZE_X86_MATH_MASK_EXP

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
