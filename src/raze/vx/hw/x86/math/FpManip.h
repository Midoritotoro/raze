#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_FPMANIP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_FPMANIP_H_
#include <src/raze/vx/hw/x86/math/Common.h>
#include <src/raze/vx/hw/x86/arithmetic/Floor.h>
#include <climits>
#if defined(raze_processor_x86)

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_imax(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return ps<T> ? _mm512_max_epi32(a, b) : _mm512_max_epi64(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA> && ps<T>) return _mm256_max_epi32(a, b);
    else if constexpr (sizeof(V) == 16 && has_sse41<ISA> && ps<T>) return _mm_max_epi32(a, b);
    else {
        using I = x86m_int_t<T>;
        constexpr sizetype N = sizeof(V) / sizeof(I);
        alignas(sizeof(V)) I ba[N], bb[N];
        store_(x86_tag{}, ba, a, aligned_policy{});
        store_(x86_tag{}, bb, b, aligned_policy{});
        for (sizetype i = 0; i < N; ++i) if (bb[i] > ba[i]) ba[i] = bb[i];
        return load_<ISA, x86m_ivec_t<sizeof(V)>>(x86_tag{}, ba, aligned_policy{});
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_imin(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return ps<T> ? _mm512_min_epi32(a, b) : _mm512_min_epi64(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA> && ps<T>) return _mm256_min_epi32(a, b);
    else if constexpr (sizeof(V) == 16 && has_sse41<ISA> && ps<T>) return _mm_min_epi32(a, b);
    else {
        using I = x86m_int_t<T>;
        constexpr sizetype N = sizeof(V) / sizeof(I);
        alignas(sizeof(V)) I ba[N], bb[N];
        store_(x86_tag{}, ba, a, aligned_policy{});
        store_(x86_tag{}, bb, b, aligned_policy{});
        for (sizetype i = 0; i < N; ++i) if (bb[i] < ba[i]) ba[i] = bb[i];
        return load_<ISA, x86m_ivec_t<sizeof(V)>>(x86_tag{}, ba, aligned_policy{});
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV>
raze_nodiscard raze_always_inline V ldexp_(x86_tag, V x, IV n) noexcept {
    if constexpr (arithmetic_type<V>) return std::ldexp(x, static_cast<int>(n));
    else {
        const auto k = as<x86m_ivec_t<sizeof(V)>>(n);
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
        if constexpr (sizeof(V) == 64) {
            if constexpr (ps<T>) return as<V>(_mm512_scalef_ps(as<__m512>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
            else return as<V>(_mm512_scalef_pd(as<__m512d>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (sizeof(V) == 32) {
                if constexpr (ps<T>) return as<V>(_mm256_scalef_ps(as<__m256>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
                else return as<V>(_mm256_scalef_pd(as<__m256d>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
            }
            else {
                if constexpr (ps<T>) return as<V>(_mm_scalef_ps(as<__m128>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
                else return as<V>(_mm_scalef_pd(as<__m128d>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
            }
        }
#endif
        // 3-way split keeps every factor in normal range even for subnormal -> MAX shifts (+278 / +2100)
        constexpr x86m_int_t<T> k_lim = ps<T> ? 278 : 2100;
        const auto kc = x86m_imin<ISA, T, V>(x86m_imax<ISA, T, V>(k, x86m_set1_i<ISA, T, V>(-k_lim)), x86m_set1_i<ISA, T, V>(k_lim));
        const auto k1 = x86m_israi1<ISA, T, V>(kc);
        const auto k2 = x86m_isub<ISA, T, V>(kc, k1);
        const auto k1a = x86m_israi1<ISA, T, V>(k1);
        const auto k1b = x86m_isub<ISA, T, V>(k1, k1a);
        const auto k2a = x86m_israi1<ISA, T, V>(k2);
        const auto k2b = x86m_isub<ISA, T, V>(k2, k2a);
        V r = x86m_mul<ISA, T>(x, x86m_pow2_from_int<ISA, T, V>(k1a));
        r = x86m_mul<ISA, T>(r, x86m_pow2_from_int<ISA, T, V>(k1b));
        r = x86m_mul<ISA, T>(r, x86m_pow2_from_int<ISA, T, V>(k2a));
        r = x86m_mul<ISA, T>(r, x86m_pow2_from_int<ISA, T, V>(k2b));
        return r;
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV = x86m_ivec_t<sizeof(V)>>
raze_always_inline void frexp_out_(x86_tag, V x, V& out_m, IV& out_e) noexcept {
    if constexpr (arithmetic_type<V>) { int e = 0; out_m = std::frexp(x, &e); out_e = static_cast<IV>(e); }
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V ax = x86m_abs<ISA, T>(x);
        const auto is_spec = x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(ax, zero), x86m_is_not_finite<ISA, T>(ax));
        const V xs = x86m_select<ISA, T>(is_spec, x86m_set1<ISA, T, V>(T(1)), ax);
        x86m_ivec_t<sizeof(V)> e;
        const V m = x86m_normalize_pos<ISA, T>(xs, e);
        const V mr = x86m_or<ISA, T>(x86m_mul<ISA, T>(m, x86m_set1<ISA, T, V>(T(0.5))), x86m_signmask_of<ISA, T>(x));
        const auto er = x86m_iadd<ISA, T, V>(e, x86m_set1_i<ISA, T, V>(1));
        out_m = x86m_select<ISA, T>(is_spec, x, mr);
        out_e = as<IV>(x86m_select<ISA, T>(is_spec, zero, as<V>(er)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV = x86m_ivec_t<sizeof(V)>>
raze_nodiscard raze_always_inline std::pair<V, IV> frexp_(x86_tag, V x) noexcept {
    V m{}; IV e{};
    frexp_out_<ISA, T>(x86_tag{}, x, m, e);
    return { m, e };
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V logb_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return std::logb(x);
    else {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
        if constexpr (sizeof(V) == 64) {
            if constexpr (ps<T>) return as<V>(_mm512_getexp_ps(as<__m512>(x)));
            else return as<V>(_mm512_getexp_pd(as<__m512d>(x)));
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (sizeof(V) == 32) {
                if constexpr (ps<T>) return as<V>(_mm256_getexp_ps(as<__m256>(x)));
                else return as<V>(_mm256_getexp_pd(as<__m256d>(x)));
            }
            else {
                if constexpr (ps<T>) return as<V>(_mm_getexp_ps(as<__m128>(x)));
                else return as<V>(_mm_getexp_pd(as<__m128d>(x)));
            }
        }
#endif
        const V zero = x86m_zero<ISA, T, V>();
        const V inf = x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity());
        const V ax = x86m_abs<ISA, T>(x);
        const auto is_z = x86m_cmp_eq<ISA, T>(ax, zero);
        const auto is_nf = x86m_is_not_finite<ISA, T>(ax);
        const V xs = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(is_z, is_nf), x86m_set1<ISA, T, V>(T(1)), ax);
        x86m_ivec_t<sizeof(V)> e;
        (void)x86m_normalize_pos<ISA, T>(xs, e);
        V r = x86m_cvt_int_to_fp<ISA, T, V>(e);
        r = x86m_select<ISA, T>(is_z, x86m_neg<ISA, T>(inf), r);
        r = x86m_select<ISA, T>(x86m_is_inf<ISA, T>(ax), inf, r);
        return x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, r);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV = x86m_ivec_t<sizeof(V)>>
raze_nodiscard raze_always_inline IV ilogb_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return static_cast<IV>(std::ilogb(x));
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V ax = x86m_abs<ISA, T>(x);
        const auto is_z = x86m_cmp_eq<ISA, T>(ax, zero);
        const auto is_inf = x86m_is_inf<ISA, T>(ax);
        const auto is_nan = x86m_is_nan<ISA, T>(x);
        const V xs = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(is_z, x86m_mask_or<ISA, T, V>(is_inf, is_nan)), x86m_set1<ISA, T, V>(T(1)), ax);
        x86m_ivec_t<sizeof(V)> e;
        (void)x86m_normalize_pos<ISA, T>(xs, e);
        e = as<x86m_ivec_t<sizeof(V)>>(x86m_select<ISA, T>(is_z, as<V>(x86m_set1_i<ISA, T, V>(static_cast<x86m_int_t<T>>(FP_ILOGB0))), as<V>(e)));
        e = as<x86m_ivec_t<sizeof(V)>>(x86m_select<ISA, T>(is_inf, as<V>(x86m_set1_i<ISA, T, V>(static_cast<x86m_int_t<T>>(INT_MAX))), as<V>(e)));
        e = as<x86m_ivec_t<sizeof(V)>>(x86m_select<ISA, T>(is_nan, as<V>(x86m_set1_i<ISA, T, V>(static_cast<x86m_int_t<T>>(FP_ILOGBNAN))), as<V>(e)));
        return as<IV>(e);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_always_inline void modf_out_(x86_tag, V x, V& out_f, V& out_i) noexcept {
    if constexpr (arithmetic_type<V>) out_f = std::modf(x, &out_i);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V ip = x86m_trunc<ISA, T>(x);
        V fr = x86m_sub<ISA, T>(x, ip);
        const V signed_zero = x86m_or<ISA, T>(zero, x86m_signmask_of<ISA, T>(x));
        fr = x86m_select<ISA, T>(x86m_mask_or<ISA, T, V>(x86m_cmp_eq<ISA, T>(fr, zero), x86m_is_inf<ISA, T>(x)), signed_zero, fr);
        out_f = x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, fr);
        out_i = x86m_select<ISA, T>(x86m_is_nan<ISA, T>(x), x, ip);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> modf_(x86_tag, V x) noexcept {
    V f{}, ip{};
    modf_out_<ISA, T>(x86_tag{}, x, f, ip);
    return { f, ip };
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V fract_(x86_tag, V x) noexcept {
    if constexpr (arithmetic_type<V>) return cpu_scalar_fract(x);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const V ip = floor_<ISA, T>(x86_tag{}, x);
        V r = x86m_sub<ISA, T>(x, ip);
        r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(r, zero), zero, r);
        return x86m_select<ISA, T>(x86m_is_not_finite<ISA, T>(x), x86m_set1<ISA, T, V>(std::numeric_limits<T>::quiet_NaN()), r);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V nextafter_(x86_tag, V x, V y) noexcept {
    if constexpr (arithmetic_type<V>) return std::nextafter(x, y);
    else {
        const V zero = x86m_zero<ISA, T, V>();
        const auto xi = as<x86m_ivec_t<sizeof(V)>>(x);
        const auto one_i = x86m_set1_i<ISA, T, V>(1);
        const auto inc = x86m_mask_or<ISA, T, V>(
            x86m_mask_and<ISA, T, V>(x86m_cmp_gt<ISA, T>(x, zero), x86m_cmp_gt<ISA, T>(y, x)),
            x86m_mask_and<ISA, T, V>(x86m_cmp_lt<ISA, T>(x, zero), x86m_cmp_lt<ISA, T>(y, x)));
        const V stepped = as<V>(x86m_select<ISA, T>(inc, as<V>(x86m_iadd<ISA, T, V>(xi, one_i)), as<V>(x86m_isub<ISA, T, V>(xi, one_i))));
        const V dmin = x86m_or<ISA, T>(x86m_set1<ISA, T, V>(std::numeric_limits<T>::denorm_min()), x86m_signmask_of<ISA, T>(y));
        V r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, zero), dmin, stepped);
        r = x86m_select<ISA, T>(x86m_cmp_eq<ISA, T>(x, y), y, r);
        return x86m_select<ISA, T>(x86m_cmp_unord<ISA, T>(x, y), x86m_add<ISA, T>(x, y), r);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(x86_tag, V x, IV n, M mask) noexcept { return select_<ISA, T>(x86_tag{}, ldexp_<ISA, T>(x86_tag{}, x, n), mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(x86_tag, V x, IV n, M mask, V src) noexcept { return select_<ISA, T>(x86_tag{}, ldexp_<ISA, T>(x86_tag{}, x, n), src, mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V logb_(x86_tag, V x, M mask) noexcept { return select_<ISA, T>(x86_tag{}, logb_<ISA, T>(x86_tag{}, x), mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V logb_(x86_tag, V x, M mask, V src) noexcept { return select_<ISA, T>(x86_tag{}, logb_<ISA, T>(x86_tag{}, x), src, mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V fract_(x86_tag, V x, M mask) noexcept { return select_<ISA, T>(x86_tag{}, fract_<ISA, T>(x86_tag{}, x), mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V fract_(x86_tag, V x, M mask, V src) noexcept { return select_<ISA, T>(x86_tag{}, fract_<ISA, T>(x86_tag{}, x), src, mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V nextafter_(x86_tag, V x, V y, M mask) noexcept { return select_<ISA, T>(x86_tag{}, nextafter_<ISA, T>(x86_tag{}, x, y), mask); }
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V nextafter_(x86_tag, V x, V y, M mask, V src) noexcept { return select_<ISA, T>(x86_tag{}, nextafter_<ISA, T>(x86_tag{}, x, y), src, mask); }

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif

