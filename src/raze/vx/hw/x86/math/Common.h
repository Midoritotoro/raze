#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_COMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MATH_COMMON_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/construct/Broadcast.h>
#include <src/raze/vx/hw/x86/arithmetic/Add.h>
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/arithmetic/Mul.h>
#include <src/raze/vx/hw/x86/arithmetic/Div.h>
#include <src/raze/vx/hw/x86/arithmetic/Sqrt.h>
#include <src/raze/vx/hw/x86/arithmetic/Fma.h>
#include <src/raze/vx/hw/x86/arithmetic/Fms.h>
#include <src/raze/vx/hw/x86/arithmetic/Fnma.h>
#include <src/raze/vx/hw/x86/arithmetic/Abs.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/arithmetic/Floor.h>
#include <src/raze/vx/hw/x86/arithmetic/Trunc.h>
#include <src/raze/vx/hw/x86/arithmetic/Nearest.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#include <src/raze/vx/hw/x86/bitwise/BitOr.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/vx/hw/x86/bitwise/Andnot.h>
#include <src/raze/vx/hw/x86/merge/Select.h>
#include <src/raze/vx/hw/x86/memory/Load.h>
#include <src/raze/vx/hw/x86/memory/Store.h>
#include <src/raze/vx/hw/cpu/Math.h>
#include <bit>
#include <cmath>
#include <limits>

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T>
using x86m_int_t = std::conditional_t<sizeof(T) == 4, i32, i64>;

template <std::floating_point T>
using x86m_uint_t = std::conditional_t<sizeof(T) == 4, u32, u64>;

template <int Bytes>
using x86m_ivec_t = std::conditional_t<Bytes == 16, __m128i,
    std::conditional_t<Bytes == 32, __m256i, __m512i>>;

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_set1(T v) noexcept {
    return broadcast_<ISA, V>(x86_tag{}, v);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_set1_i(x86m_int_t<T> v) noexcept {
    using IV = x86m_ivec_t<sizeof(V)>;
    return broadcast_<ISA, IV>(x86_tag{}, v);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_zero() noexcept {
    if constexpr (sizeof(V) == 16) return ps<T> ? as<V>(_mm_setzero_ps()) : as<V>(_mm_setzero_pd());
    else if constexpr (sizeof(V) == 32) return ps<T> ? as<V>(_mm256_setzero_ps()) : as<V>(_mm256_setzero_pd());
    else return ps<T> ? as<V>(_mm512_setzero_ps()) : as<V>(_mm512_setzero_pd());
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_add(V a, V b) noexcept { return add_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_sub(V a, V b) noexcept { return sub_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_mul(V a, V b) noexcept { return mul_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_div(V a, V b) noexcept { return div_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_sqrt(V a) noexcept { return sqrt_<ISA, T>(x86_tag{}, a); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_fmadd(V a, V b, V c) noexcept { return fma_<ISA, T>(x86_tag{}, a, b, c); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_fmsub(V a, V b, V c) noexcept { return fms_<ISA, T>(x86_tag{}, a, b, c); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_fnmadd(V a, V b, V c) noexcept { return fnma_<ISA, T>(x86_tag{}, a, b, c); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_abs(V a) noexcept { return abs_<ISA, T>(x86_tag{}, a); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_neg(V a) noexcept { return negate_<ISA, T>(x86_tag{}, a); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_min(V a, V b) noexcept { return vertical_min_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_max(V a, V b) noexcept { return vertical_max_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_and(V a, V b) noexcept { return bit_and_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_or(V a, V b) noexcept { return bit_or_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_xor(V a, V b) noexcept { return bit_xor_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_andnot(V a, V b) noexcept { return bit_andnot_<ISA, T>(x86_tag{}, a, b); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_round_nearest(V a) noexcept { return nearest_<ISA, T>(x86_tag{}, a); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_floor(V a) noexcept { return floor_<ISA, T>(x86_tag{}, a); }
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_trunc(V a) noexcept { return trunc_<ISA, T>(x86_tag{}, a); }

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_signmask_of(V x) noexcept {
    const V sm = x86m_set1<ISA, T, V>(T(-0.0));
    return x86m_and<ISA, T>(x, sm);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_copysign(V mag, V sgn) noexcept {
    return x86m_or<ISA, T>(x86m_abs<ISA, T>(mag), x86m_signmask_of<ISA, T>(sgn));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_lt(V a, V b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(a), as<__m512>(b), _CMP_LT_OQ);
        else return _mm512_cmp_pd_mask(as<__m512d>(a), as<__m512d>(b), _CMP_LT_OQ);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_cmp_ps(as<__m256>(a), as<__m256>(b), _CMP_LT_OQ));
        else return as<V>(_mm256_cmp_pd(as<__m256d>(a), as<__m256d>(b), _CMP_LT_OQ));
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmplt_ps(as<__m128>(a), as<__m128>(b)));
        else return as<V>(_mm_cmplt_pd(as<__m128d>(a), as<__m128d>(b)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_le(V a, V b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(a), as<__m512>(b), _CMP_LE_OQ);
        else return _mm512_cmp_pd_mask(as<__m512d>(a), as<__m512d>(b), _CMP_LE_OQ);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_cmp_ps(as<__m256>(a), as<__m256>(b), _CMP_LE_OQ));
        else return as<V>(_mm256_cmp_pd(as<__m256d>(a), as<__m256d>(b), _CMP_LE_OQ));
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmple_ps(as<__m128>(a), as<__m128>(b)));
        else return as<V>(_mm_cmple_pd(as<__m128d>(a), as<__m128d>(b)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_gt(V a, V b) noexcept {
    return x86m_cmp_lt<ISA, T>(b, a);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_ge(V a, V b) noexcept {
    return x86m_cmp_le<ISA, T>(b, a);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_eq(V a, V b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(a), as<__m512>(b), _CMP_EQ_OQ);
        else return _mm512_cmp_pd_mask(as<__m512d>(a), as<__m512d>(b), _CMP_EQ_OQ);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_cmp_ps(as<__m256>(a), as<__m256>(b), _CMP_EQ_OQ));
        else return as<V>(_mm256_cmp_pd(as<__m256d>(a), as<__m256d>(b), _CMP_EQ_OQ));
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmpeq_ps(as<__m128>(a), as<__m128>(b)));
        else return as<V>(_mm_cmpeq_pd(as<__m128d>(a), as<__m128d>(b)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_neq(V a, V b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(a), as<__m512>(b), _CMP_NEQ_UQ);
        else return _mm512_cmp_pd_mask(as<__m512d>(a), as<__m512d>(b), _CMP_NEQ_UQ);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_cmp_ps(as<__m256>(a), as<__m256>(b), _CMP_NEQ_UQ));
        else return as<V>(_mm256_cmp_pd(as<__m256d>(a), as<__m256d>(b), _CMP_NEQ_UQ));
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmpneq_ps(as<__m128>(a), as<__m128>(b)));
        else return as<V>(_mm_cmpneq_pd(as<__m128d>(a), as<__m128d>(b)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_cmp_unord(V a, V b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(a), as<__m512>(b), _CMP_UNORD_Q);
        else return _mm512_cmp_pd_mask(as<__m512d>(a), as<__m512d>(b), _CMP_UNORD_Q);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_cmp_ps(as<__m256>(a), as<__m256>(b), _CMP_UNORD_Q));
        else return as<V>(_mm256_cmp_pd(as<__m256d>(a), as<__m256d>(b), _CMP_UNORD_Q));
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmpunord_ps(as<__m128>(a), as<__m128>(b)));
        else return as<V>(_mm_cmpunord_pd(as<__m128d>(a), as<__m128d>(b)));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_is_nan(V a) noexcept {
    return x86m_cmp_unord<ISA, T>(a, a);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_is_inf(V a) noexcept {
    return x86m_cmp_eq<ISA, T>(x86m_abs<ISA, T>(a), x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity()));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline auto x86m_mask_or(M a, M b) noexcept {
    if constexpr (std::is_integral_v<M>) return static_cast<M>(a | b);
    else return x86m_or<ISA, T>(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_is_not_finite(V a) noexcept {
    return x86m_mask_or<ISA, T, V>(
        x86m_cmp_ge<ISA, T>(x86m_abs<ISA, T>(a), x86m_set1<ISA, T, V>(std::numeric_limits<T>::infinity())),
        x86m_is_nan<ISA, T>(a));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_twoprod_err(V a, V b, V prod) noexcept {
    if constexpr (has_fma3<ISA>) return x86m_fmsub<ISA, T>(a, b, prod);
    else {
        const V c = x86m_set1<ISA, T, V>(ps<T> ? T(4097.0f) : T(134217729.0));
        const V ta = x86m_mul<ISA, T>(c, a);
        const V ah = x86m_sub<ISA, T>(ta, x86m_sub<ISA, T>(ta, a));
        const V al = x86m_sub<ISA, T>(a, ah);
        const V tb = x86m_mul<ISA, T>(c, b);
        const V bh = x86m_sub<ISA, T>(tb, x86m_sub<ISA, T>(tb, b));
        const V bl = x86m_sub<ISA, T>(b, bh);
        const V e1 = x86m_sub<ISA, T>(x86m_mul<ISA, T>(ah, bh), prod);
        const V e2 = x86m_add<ISA, T>(x86m_add<ISA, T>(e1, x86m_mul<ISA, T>(ah, bl)), x86m_mul<ISA, T>(al, bh));
        return x86m_add<ISA, T>(e2, x86m_mul<ISA, T>(al, bl));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline auto x86m_mask_and(M a, M b) noexcept {
    if constexpr (std::is_integral_v<M>) return static_cast<M>(a & b);
    else return x86m_and<ISA, T>(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline auto x86m_mask_andnot(M a, M b) noexcept {
    if constexpr (std::is_integral_v<M>) return static_cast<M>((~a) & b);
    else return x86m_andnot<ISA, T>(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline V x86m_select(M mask, V a, V b) noexcept {
    if constexpr (std::is_integral_v<M>) {
        if constexpr (ps<T>) return as<V>(_mm512_mask_blend_ps(mask, as<__m512>(b), as<__m512>(a)));
        else return as<V>(_mm512_mask_blend_pd(mask, as<__m512d>(b), as<__m512d>(a)));
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return as<V>(_mm256_blendv_ps(as<__m256>(b), as<__m256>(a), as<__m256>(mask)));
        else return as<V>(_mm256_blendv_pd(as<__m256d>(b), as<__m256d>(a), as<__m256d>(mask)));
    }
    else if constexpr (has_sse41<ISA>) {
        if constexpr (ps<T>) return as<V>(_mm_blendv_ps(as<__m128>(b), as<__m128>(a), as<__m128>(mask)));
        else return as<V>(_mm_blendv_pd(as<__m128d>(b), as<__m128d>(a), as<__m128d>(mask)));
    }
    else {
        return x86m_or<ISA, T>(x86m_and<ISA, T>(mask, a), x86m_andnot<ISA, T>(mask, b));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline bool x86m_any(M mask) noexcept {
    if constexpr (std::is_integral_v<M>) return mask != 0;
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return _mm256_movemask_ps(as<__m256>(mask)) != 0;
        else return _mm256_movemask_pd(as<__m256d>(mask)) != 0;
    }
    else {
        if constexpr (ps<T>) return _mm_movemask_ps(as<__m128>(mask)) != 0;
        else return _mm_movemask_pd(as<__m128d>(mask)) != 0;
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M>
raze_nodiscard raze_always_inline u64 x86m_movemask(M mask) noexcept {
    if constexpr (std::is_integral_v<M>) return static_cast<u64>(mask);
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return static_cast<u64>(static_cast<u32>(_mm256_movemask_ps(as<__m256>(mask))));
        else return static_cast<u64>(static_cast<u32>(_mm256_movemask_pd(as<__m256d>(mask))));
    }
    else {
        if constexpr (ps<T>) return static_cast<u64>(static_cast<u32>(_mm_movemask_ps(as<__m128>(mask))));
        else return static_cast<u64>(static_cast<u32>(_mm_movemask_pd(as<__m128d>(mask))));
    }
}

// Convert floating-point vector to signed integer vector (round-to-nearest)
// Note: for f64 without AVX-512DQ, assumes |x| < 2^30.
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_cvt_fp_to_int(V x) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cvtps_epi32(as<__m512>(x));
        else {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA>) return _mm512_cvtpd_epi64(as<__m512d>(x));
#endif
            return _mm512_cvtepi32_epi64(_mm512_cvtpd_epi32(as<__m512d>(x)));
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) return _mm256_cvtps_epi32(as<__m256>(x));
        else {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA> && has_avx512vl<ISA>) return _mm256_cvtpd_epi64(as<__m256d>(x));
#endif
            if constexpr (has_avx2<ISA>) return _mm256_cvtepi32_epi64(_mm256_cvtpd_epi32(as<__m256d>(x)));
            else {
                const __m128i i32_4 = _mm256_cvtpd_epi32(as<__m256d>(x));
                const __m128i s_4 = _mm_srai_epi32(i32_4, 31);
                const __m128i lo = _mm_unpacklo_epi32(i32_4, s_4);
                const __m128i hi = _mm_unpackhi_epi32(i32_4, s_4);
                return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
            }
        }
    }
    else {
        if constexpr (ps<T>) return _mm_cvtps_epi32(as<__m128>(x));
        else {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA> && has_avx512vl<ISA>) return _mm_cvtpd_epi64(as<__m128d>(x));
#endif
            if constexpr (has_sse41<ISA>) return _mm_cvtepi32_epi64(_mm_cvtpd_epi32(as<__m128d>(x)));
            else {
                const __m128i i32_2 = _mm_cvtpd_epi32(as<__m128d>(x));
                return _mm_unpacklo_epi32(i32_2, _mm_srai_epi32(i32_2, 31));
            }
        }
    }
}

// Convert signed integer vector (i32 for f32, i64 for f64 with |k| < 2^51) to floating-point vector
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_cvt_int_to_fp(x86m_ivec_t<sizeof(V)> k) noexcept {
    if constexpr (ps<T>) {
        if constexpr (sizeof(V) == 64) return as<V>(_mm512_cvtepi32_ps(k));
        else if constexpr (sizeof(V) == 32) return as<V>(_mm256_cvtepi32_ps(k));
        else return as<V>(_mm_cvtepi32_ps(k));
    }
    else {
        if constexpr (sizeof(V) == 64) {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA>) return as<V>(_mm512_cvtepi64_pd(k));
#endif
            const __m512i bias = _mm512_set1_epi64(0x4338000000000000LL);
            const __m512d offset = _mm512_set1_pd(6755399441055744.0);
            return as<V>(_mm512_sub_pd(as<__m512d>(_mm512_add_epi64(k, bias)), offset));
        }
        else if constexpr (sizeof(V) == 32) {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA> && has_avx512vl<ISA>) return as<V>(_mm256_cvtepi64_pd(k));
#endif
            if constexpr (has_avx2<ISA>) {
                const __m256i bias = _mm256_set1_epi64x(0x4338000000000000LL);
                const __m256d offset = _mm256_set1_pd(6755399441055744.0);
                return as<V>(_mm256_sub_pd(as<__m256d>(_mm256_add_epi64(k, bias)), offset));
            }
            else {
                const __m128i bias = _mm_set1_epi64x(0x4338000000000000LL);
                const __m128d offset = _mm_set1_pd(6755399441055744.0);
                const __m128d lo = _mm_sub_pd(as<__m128d>(_mm_add_epi64(_mm256_castsi256_si128(k), bias)), offset);
                const __m128d hi = _mm_sub_pd(as<__m128d>(_mm_add_epi64(_mm256_extractf128_si256(k, 1), bias)), offset);
                return as<V>(_mm256_insertf128_pd(_mm256_castpd128_pd256(lo), hi, 1));
            }
        }
        else {
#if RAZE_HAS_AVX512DQ_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512dq<ISA> && has_avx512vl<ISA>) return as<V>(_mm_cvtepi64_pd(k));
#endif
            const __m128i bias = _mm_set1_epi64x(0x4338000000000000LL);
            const __m128d offset = _mm_set1_pd(6755399441055744.0);
            return as<V>(_mm_sub_pd(as<__m128d>(_mm_add_epi64(k, bias)), offset));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_iadd(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return ps<T> ? _mm512_add_epi32(a, b) : _mm512_add_epi64(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) return ps<T> ? _mm256_add_epi32(a, b) : _mm256_add_epi64(a, b);
    else if constexpr (sizeof(V) == 32) {
        const __m128i lo = ps<T> ? _mm_add_epi32(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b))
                                 : _mm_add_epi64(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b));
        const __m128i hi = ps<T> ? _mm_add_epi32(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1))
                                 : _mm_add_epi64(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1));
        return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
    }
    else return ps<T> ? _mm_add_epi32(a, b) : _mm_add_epi64(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_isub(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return ps<T> ? _mm512_sub_epi32(a, b) : _mm512_sub_epi64(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) return ps<T> ? _mm256_sub_epi32(a, b) : _mm256_sub_epi64(a, b);
    else if constexpr (sizeof(V) == 32) {
        const __m128i lo = ps<T> ? _mm_sub_epi32(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b))
                                 : _mm_sub_epi64(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b));
        const __m128i hi = ps<T> ? _mm_sub_epi32(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1))
                                 : _mm_sub_epi64(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1));
        return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
    }
    else return ps<T> ? _mm_sub_epi32(a, b) : _mm_sub_epi64(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_iand(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return _mm512_and_si512(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) return _mm256_and_si256(a, b);
    else if constexpr (sizeof(V) == 32) return as<__m256i>(_mm256_and_ps(as<__m256>(a), as<__m256>(b)));
    else return _mm_and_si128(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_ior(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) return _mm512_or_si512(a, b);
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) return _mm256_or_si256(a, b);
    else if constexpr (sizeof(V) == 32) return as<__m256i>(_mm256_or_ps(as<__m256>(a), as<__m256>(b)));
    else return _mm_or_si128(a, b);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, int Shift>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_islli(x86m_ivec_t<sizeof(V)> a) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_slli_epi32(a, Shift);
        else return _mm512_slli_epi64(a, Shift);
    }
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) {
        if constexpr (ps<T>) return _mm256_slli_epi32(a, Shift);
        else return _mm256_slli_epi64(a, Shift);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) {
            const __m128i lo = _mm_slli_epi32(_mm256_castsi256_si128(a), Shift);
            const __m128i hi = _mm_slli_epi32(_mm256_extractf128_si256(a, 1), Shift);
            return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
        }
        else {
            const __m128i lo = _mm_slli_epi64(_mm256_castsi256_si128(a), Shift);
            const __m128i hi = _mm_slli_epi64(_mm256_extractf128_si256(a, 1), Shift);
            return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
        }
    }
    else {
        if constexpr (ps<T>) return _mm_slli_epi32(a, Shift);
        else return _mm_slli_epi64(a, Shift);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, int Shift>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_isrli(x86m_ivec_t<sizeof(V)> a) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_srli_epi32(a, Shift);
        else return _mm512_srli_epi64(a, Shift);
    }
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) {
        if constexpr (ps<T>) return _mm256_srli_epi32(a, Shift);
        else return _mm256_srli_epi64(a, Shift);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (ps<T>) {
            const __m128i lo = _mm_srli_epi32(_mm256_castsi256_si128(a), Shift);
            const __m128i hi = _mm_srli_epi32(_mm256_extractf128_si256(a, 1), Shift);
            return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
        }
        else {
            const __m128i lo = _mm_srli_epi64(_mm256_castsi256_si128(a), Shift);
            const __m128i hi = _mm_srli_epi64(_mm256_extractf128_si256(a, 1), Shift);
            return _mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1);
        }
    }
    else {
        if constexpr (ps<T>) return _mm_srli_epi32(a, Shift);
        else return _mm_srli_epi64(a, Shift);
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline x86m_ivec_t<sizeof(V)> x86m_israi1(x86m_ivec_t<sizeof(V)> a) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_srai_epi32(a, 1);
        else return _mm512_srai_epi64(a, 1);
    }
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) {
        if constexpr (ps<T>) return _mm256_srai_epi32(a, 1);
        else {
            const __m256i sign = _mm256_and_si256(a, _mm256_set1_epi64x(static_cast<long long>(0x8000000000000000ull)));
            return _mm256_or_si256(_mm256_srli_epi64(a, 1), sign);
        }
    }
    else if constexpr (sizeof(V) == 32) {
        auto s1 = [](__m128i v) raze_always_inline_lambda {
            if constexpr (ps<T>) return _mm_srai_epi32(v, 1);
            else return _mm_or_si128(_mm_srli_epi64(v, 1),
                _mm_and_si128(v, _mm_set1_epi64x(static_cast<long long>(0x8000000000000000ull))));
        };
        return _mm256_insertf128_si256(_mm256_castsi128_si256(s1(_mm256_castsi256_si128(a))), s1(_mm256_extractf128_si256(a, 1)), 1);
    }
    else {
        if constexpr (ps<T>) return _mm_srai_epi32(a, 1);
        else return _mm_or_si128(_mm_srli_epi64(a, 1),
            _mm_and_si128(a, _mm_set1_epi64x(static_cast<long long>(0x8000000000000000ull))));
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_pow2_from_int(x86m_ivec_t<sizeof(V)> k) noexcept {
    constexpr int mant = ps<T> ? 23 : 52;
    constexpr x86m_int_t<T> bias = ps<T> ? 127 : 1023;
    const auto bits = x86m_islli<ISA, T, V, mant>(x86m_iadd<ISA, T, V>(k, x86m_set1_i<ISA, T, V>(bias)));
    return as<V>(bits);
}

// Multiply x by 2^k (k clamped to safe range for non-AVX-512 paths)
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_ldexp_int(V x, x86m_ivec_t<sizeof(V)> k) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return as<V>(_mm512_scalef_ps(as<__m512>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
        else return as<V>(_mm512_scalef_pd(as<__m512d>(x), x86m_cvt_int_to_fp<ISA, T, V>(k)));
    }
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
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
    // Split k = k1 + k2 so even extreme subnormal shifts stay in normal 2^k1, 2^k2 range
    const auto k1 = x86m_israi1<ISA, T, V>(k);
    const auto k2 = x86m_isub<ISA, T, V>(k, k1);
    const V p1 = x86m_pow2_from_int<ISA, T, V>(k1);
    const V p2 = x86m_pow2_from_int<ISA, T, V>(k2);
    return x86m_mul<ISA, T>(x86m_mul<ISA, T>(x, p1), p2);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_normalize_pos_fast(V x, x86m_ivec_t<sizeof(V)>& exp_out) noexcept {
    constexpr int mant = ps<T> ? 23 : 52;
    constexpr x86m_int_t<T> bias = ps<T> ? 127 : 1023;
    constexpr x86m_int_t<T> mant_mask_val = ps<T> ? 0x007FFFFF : 0x000FFFFFFFFFFFFFLL;
    constexpr x86m_int_t<T> one_bits_val = ps<T> ? 0x3F800000 : 0x3FF0000000000000LL;
    const auto xb = as<x86m_ivec_t<sizeof(V)>>(x);
    exp_out = x86m_isub<ISA, T, V>(x86m_isrli<ISA, T, V, mant>(xb), x86m_set1_i<ISA, T, V>(bias));
    return as<V>(x86m_ior<ISA, T, V>(x86m_iand<ISA, T, V>(xb, x86m_set1_i<ISA, T, V>(mant_mask_val)),
        x86m_set1_i<ISA, T, V>(one_bits_val)));
}

// Extract unbiased exponent e and mantissa m in [1, 2) for positive finite x (handles subnormals)
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_normalize_pos(V x, x86m_ivec_t<sizeof(V)>& exp_out) noexcept {
    constexpr int mant = ps<T> ? 23 : 52;
    constexpr x86m_int_t<T> bias = ps<T> ? 127 : 1023;
    constexpr x86m_int_t<T> mant_mask_val = ps<T> ? 0x007FFFFF : 0x000FFFFFFFFFFFFFLL;
    constexpr x86m_int_t<T> one_bits_val = ps<T> ? 0x3F800000 : 0x3FF0000000000000LL;
    constexpr T min_norm = ps<T> ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    constexpr T sub_scale = ps<T> ? T(16777216.0f) : T(18014398509481984.0);
    constexpr x86m_int_t<T> sub_bias = ps<T> ? 24 : 54;

    const auto is_sub = x86m_cmp_lt<ISA, T>(x, x86m_set1<ISA, T, V>(min_norm));
    const V xs = x86m_select<ISA, T>(is_sub, x86m_mul<ISA, T>(x, x86m_set1<ISA, T, V>(sub_scale)), x);
    const auto xb = as<x86m_ivec_t<sizeof(V)>>(xs);
    const auto raw_e = x86m_isub<ISA, T, V>(x86m_isrli<ISA, T, V, mant>(xb), x86m_set1_i<ISA, T, V>(bias));
    const auto e_sub = x86m_isub<ISA, T, V>(raw_e, x86m_set1_i<ISA, T, V>(sub_bias));
    exp_out = as<x86m_ivec_t<sizeof(V)>>(x86m_select<ISA, T>(is_sub, as<V>(e_sub), as<V>(raw_e)));
    return as<V>(x86m_ior<ISA, T, V>(x86m_iand<ISA, T, V>(xb, x86m_set1_i<ISA, T, V>(mant_mask_val)),
        x86m_set1_i<ISA, T, V>(one_bits_val)));
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M, class Fn>
raze_nodiscard raze_always_inline V x86m_eval_slow(V x, V fast_res, M slow_mask, Fn fn) noexcept {
    if (x86m_any<ISA, T, V>(slow_mask)) [[unlikely]] {
        constexpr sizetype N = sizeof(V) / sizeof(T);
        alignas(sizeof(V)) T bx[N];
        alignas(sizeof(V)) T br[N];
        store_(x86_tag{}, bx, x, aligned_policy{});
        store_(x86_tag{}, br, fast_res, aligned_policy{});
        u64 bits = x86m_movemask<ISA, T, V>(slow_mask);
        while (bits != 0) {
            const unsigned idx = static_cast<unsigned>(std::countr_zero(bits));
            bits &= bits - 1;
            br[idx] = static_cast<T>(fn(bx[idx]));
        }
        return load_<ISA, V>(x86_tag{}, br, aligned_policy{});
    }
    return fast_res;
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class M, class Fn>
raze_nodiscard raze_always_inline V x86m_eval_slow_bin(V x, V y, V fast_res, M slow_mask, Fn fn) noexcept {
    if (x86m_any<ISA, T, V>(slow_mask)) [[unlikely]] {
        constexpr sizetype N = sizeof(V) / sizeof(T);
        alignas(sizeof(V)) T bx[N];
        alignas(sizeof(V)) T by[N];
        alignas(sizeof(V)) T br[N];
        store_(x86_tag{}, bx, x, aligned_policy{});
        store_(x86_tag{}, by, y, aligned_policy{});
        store_(x86_tag{}, br, fast_res, aligned_policy{});
        u64 bits = x86m_movemask<ISA, T, V>(slow_mask);
        while (bits != 0) {
            const unsigned idx = static_cast<unsigned>(std::countr_zero(bits));
            bits &= bits - 1;
            br[idx] = static_cast<T>(fn(bx[idx], by[idx]));
        }
        return load_<ISA, V>(x86_tag{}, br, aligned_policy{});
    }
    return fast_res;
}

// Exact integer equality comparison (immune to FTZ/DAZ in MXCSR)
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline auto x86m_icmpeq(x86m_ivec_t<sizeof(V)> a, x86m_ivec_t<sizeof(V)> b) noexcept {
    if constexpr (sizeof(V) == 64) {
        if constexpr (ps<T>) return _mm512_cmpeq_epi32_mask(a, b);
        else return _mm512_cmpeq_epi64_mask(a, b);
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (has_avx2<ISA>) {
            if constexpr (ps<T>) return as<V>(_mm256_cmpeq_epi32(a, b));
            else return as<V>(_mm256_cmpeq_epi64(a, b));
        }
        else {
            if constexpr (ps<T>) {
                const __m128i lo = _mm_cmpeq_epi32(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b));
                const __m128i hi = _mm_cmpeq_epi32(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1));
                return as<V>(_mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1));
            }
            else {
                const __m128i lo = _mm_cmpeq_epi64(_mm256_castsi256_si128(a), _mm256_castsi256_si128(b));
                const __m128i hi = _mm_cmpeq_epi64(_mm256_extractf128_si256(a, 1), _mm256_extractf128_si256(b, 1));
                return as<V>(_mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1));
            }
        }
    }
    else {
        if constexpr (ps<T>) return as<V>(_mm_cmpeq_epi32(a, b));
        else if constexpr (has_sse41<ISA>) return as<V>(_mm_cmpeq_epi64(a, b));
        else {
            const __m128i eq32 = _mm_cmpeq_epi32(a, b);
            return as<V>(_mm_and_si128(eq32, _mm_shuffle_epi32(eq32, 0xB1)));
        }
    }
}

// Fast vector polynomial helper (Horner with FMA)
template <arch::ISA ISA, std::floating_point T, intrin_type V>
raze_nodiscard raze_always_inline V x86m_horner(V, T c0) noexcept {
    return x86m_set1<ISA, T, V>(c0);
}

template <arch::ISA ISA, std::floating_point T, intrin_type V, class ... Rest>
raze_nodiscard raze_always_inline V x86m_horner(V x, T c0, Rest ... rest) noexcept {
    return x86m_fmadd<ISA, T>(x86m_horner<ISA, T, V>(x, rest...), x, x86m_set1<ISA, T, V>(c0));
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
