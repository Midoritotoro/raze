#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/x86/arithmetic/Add.h>
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/arithmetic/Mul.h>
#include <src/raze/vx/hw/x86/arithmetic/Div.h>
#include <src/raze/vx/hw/x86/arithmetic/Abs.h>
#include <src/raze/vx/hw/x86/arithmetic/Fma.h>
#include <src/raze/vx/hw/x86/arithmetic/Fms.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/x86/bitwise/BitAnd.h>
#include <src/raze/vx/hw/x86/bitwise/BitOr.h>
#include <src/raze/vx/hw/x86/bitwise/BitXor.h>
#include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#include <src/raze/vx/hw/x86/bitwise/Andnot.h>
#include <src/raze/vx/hw/x86/bitwise/LeftShift.h>
#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/compare/Greater.h>
#include <src/raze/vx/hw/x86/compare/Less.h>
#include <src/raze/vx/hw/x86/construct/Broadcast.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/merge/Select.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V x86s_srli_w_minus_1(V x) noexcept {
    if constexpr (sizeof(V) == 16) {
        if constexpr (sizeof(T) == 4) return as<V>(_mm_srli_epi32(as<__m128i>(x), 31));
        else return as<V>(_mm_srli_epi64(as<__m128i>(x), 63));
    }
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) {
        if constexpr (sizeof(T) == 4) return as<V>(_mm256_srli_epi32(as<__m256i>(x), 31));
        else return as<V>(_mm256_srli_epi64(as<__m256i>(x), 63));
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (sizeof(T) == 4) return as<V>(_mm512_srli_epi32(as<__m512i>(x), 31));
        else return as<V>(_mm512_srli_epi64(as<__m512i>(x), 63));
    }
    else {
        const __m128i lo = sizeof(T) == 4 ? _mm_srli_epi32(_mm256_castsi256_si128(as<__m256i>(x)), 31)
                                          : _mm_srli_epi64(_mm256_castsi256_si128(as<__m256i>(x)), 63);
        const __m128i hi = sizeof(T) == 4 ? _mm_srli_epi32(_mm256_extractf128_si256(as<__m256i>(x), 1), 31)
                                          : _mm_srli_epi64(_mm256_extractf128_si256(as<__m256i>(x), 1), 63);
        return as<V>(_mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1));
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V x86s_select_sign(V cond, V a, V b) noexcept {
    // Select a where sign bit of cond is 1 (cond < 0), else b
    const auto m = less_<ISA, T>(x86_tag{}, cond, zero_<ISA, V, T>(x86_tag{}));
    return select_<ISA, T>(x86_tag{}, a, b, m);
}

// ============================================================================
// add_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V add_sat_(x86_tag, V x, V y) noexcept {
    if constexpr (std::floating_point<T>) return add_<ISA, T>(x86_tag{}, x, y);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::add_sat(x, y);
    else if constexpr (sizeof(V) == 16) {
        if constexpr (epi8<T>) return as<V>(_mm_adds_epi8(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_adds_epu8(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_adds_epi16(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_adds_epu16(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu32<T>) {
            if constexpr (has_sse41<ISA>) return as<V>(_mm_add_epi32(_mm_min_epu32(as<__m128i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m128i>(y))), as<__m128i>(y)));
            else {
                const auto s = as<V>(_mm_add_epi32(as<__m128i>(x), as<__m128i>(y)));
                const auto carry = less_<ISA, T>(x86_tag{}, s, x);
                return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()), s, carry);
            }
        }
        else if constexpr (epu64<T>) {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512vl<ISA>) return as<V>(_mm_add_epi64(_mm_min_epu64(as<__m128i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m128i>(y))), as<__m128i>(y)));
#endif
            const auto s = as<V>(_mm_add_epi64(as<__m128i>(x), as<__m128i>(y)));
            const auto carry = less_<ISA, T>(x86_tag{}, s, x);
            return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()), s, carry);
        }
        else {
            const auto sum = add_<ISA, T>(x86_tag{}, x, y);
            const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, sum), bit_xor_<ISA, T>(x86_tag{}, y, sum));
            const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
            return x86s_select_sign<ISA, T>(ovf, sat, sum);
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (has_avx2<ISA>) {
            if constexpr (epi8<T>) return as<V>(_mm256_adds_epi8(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu8<T>) return as<V>(_mm256_adds_epu8(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epi16<T>) return as<V>(_mm256_adds_epi16(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu16<T>) return as<V>(_mm256_adds_epu16(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu32<T>) return as<V>(_mm256_add_epi32(_mm256_min_epu32(as<__m256i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m256i>(y))), as<__m256i>(y)));
            else if constexpr (epu64<T>) {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
                if constexpr (has_avx512vl<ISA>) return as<V>(_mm256_add_epi64(_mm256_min_epu64(as<__m256i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m256i>(y))), as<__m256i>(y)));
#endif
                const auto s = as<V>(_mm256_add_epi64(as<__m256i>(x), as<__m256i>(y)));
                const auto carry = less_<ISA, T>(x86_tag{}, s, x);
                return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()), s, carry);
            }
            else {
                const auto sum = add_<ISA, T>(x86_tag{}, x, y);
                const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, sum), bit_xor_<ISA, T>(x86_tag{}, y, sum));
                const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
                return x86s_select_sign<ISA, T>(ovf, sat, sum);
            }
        }
        else {
            const auto lo = add_sat_<arch::ISA::SSE42, T>(x86_tag{}, _mm256_castsi256_si128(as<__m256i>(x)), _mm256_castsi256_si128(as<__m256i>(y)));
            const auto hi = add_sat_<arch::ISA::SSE42, T>(x86_tag{}, _mm256_extractf128_si256(as<__m256i>(x), 1), _mm256_extractf128_si256(as<__m256i>(y), 1));
            return as<V>(_mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1));
        }
    }
    else { // 64
        if constexpr (epi8<T> && has_avx512bw<ISA>) return as<V>(_mm512_adds_epi8(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T> && has_avx512bw<ISA>) return as<V>(_mm512_adds_epu8(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T> && has_avx512bw<ISA>) return as<V>(_mm512_adds_epi16(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T> && has_avx512bw<ISA>) return as<V>(_mm512_adds_epu16(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu32<T>) return as<V>(_mm512_add_epi32(_mm512_min_epu32(as<__m512i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m512i>(y))), as<__m512i>(y)));
        else if constexpr (epu64<T>) return as<V>(_mm512_add_epi64(_mm512_min_epu64(as<__m512i>(x), bit_not_<ISA, T>(x86_tag{}, as<__m512i>(y))), as<__m512i>(y)));
        else if constexpr (sizeof(T) >= 4) {
            const auto sum = add_<ISA, T>(x86_tag{}, x, y);
            const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, sum), bit_xor_<ISA, T>(x86_tag{}, y, sum));
            const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
            return x86s_select_sign<ISA, T>(ovf, sat, sum);
        }
        else {
            const auto lo = add_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_castsi512_si256(as<__m512i>(x)), _mm512_castsi512_si256(as<__m512i>(y)));
            const auto hi = add_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_extracti64x4_epi64(as<__m512i>(x), 1), _mm512_extracti64x4_epi64(as<__m512i>(y), 1));
            return as<V>(_mm512_inserti64x4(_mm512_castsi256_si512(lo), hi, 1));
        }
    }
}

// ============================================================================
// sub_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sub_sat_(x86_tag, V x, V y) noexcept {
    if constexpr (std::floating_point<T>) return sub_<ISA, T>(x86_tag{}, x, y);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::sub_sat(x, y);
    else if constexpr (sizeof(V) == 16) {
        if constexpr (epi8<T>) return as<V>(_mm_subs_epi8(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_subs_epu8(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_subs_epi16(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_subs_epu16(as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu32<T>) {
            if constexpr (has_sse41<ISA>) return as<V>(_mm_sub_epi32(_mm_max_epu32(as<__m128i>(x), as<__m128i>(y)), as<__m128i>(y)));
            else {
                const auto d = as<V>(_mm_sub_epi32(as<__m128i>(x), as<__m128i>(y)));
                const auto borrow = less_<ISA, T>(x86_tag{}, x, y);
                return select_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), d, borrow);
            }
        }
        else if constexpr (epu64<T>) {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
            if constexpr (has_avx512vl<ISA>) return as<V>(_mm_sub_epi64(_mm_max_epu64(as<__m128i>(x), as<__m128i>(y)), as<__m128i>(y)));
#endif
            const auto d = as<V>(_mm_sub_epi64(as<__m128i>(x), as<__m128i>(y)));
            const auto borrow = less_<ISA, T>(x86_tag{}, x, y);
            return select_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), d, borrow);
        }
        else {
            const auto diff = sub_<ISA, T>(x86_tag{}, x, y);
            const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, y), bit_xor_<ISA, T>(x86_tag{}, x, diff));
            const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
            return x86s_select_sign<ISA, T>(ovf, sat, diff);
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (has_avx2<ISA>) {
            if constexpr (epi8<T>) return as<V>(_mm256_subs_epi8(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu8<T>) return as<V>(_mm256_subs_epu8(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epi16<T>) return as<V>(_mm256_subs_epi16(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu16<T>) return as<V>(_mm256_subs_epu16(as<__m256i>(x), as<__m256i>(y)));
            else if constexpr (epu32<T>) return as<V>(_mm256_sub_epi32(_mm256_max_epu32(as<__m256i>(x), as<__m256i>(y)), as<__m256i>(y)));
            else if constexpr (epu64<T>) {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
                if constexpr (has_avx512vl<ISA>) return as<V>(_mm256_sub_epi64(_mm256_max_epu64(as<__m256i>(x), as<__m256i>(y)), as<__m256i>(y)));
#endif
                const auto d = as<V>(_mm256_sub_epi64(as<__m256i>(x), as<__m256i>(y)));
                const auto borrow = less_<ISA, T>(x86_tag{}, x, y);
                return select_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), d, borrow);
            }
            else {
                const auto diff = sub_<ISA, T>(x86_tag{}, x, y);
                const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, y), bit_xor_<ISA, T>(x86_tag{}, x, diff));
                const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
                return x86s_select_sign<ISA, T>(ovf, sat, diff);
            }
        }
        else {
            const auto lo = sub_sat_<arch::ISA::SSE42, T>(x86_tag{}, _mm256_castsi256_si128(as<__m256i>(x)), _mm256_castsi256_si128(as<__m256i>(y)));
            const auto hi = sub_sat_<arch::ISA::SSE42, T>(x86_tag{}, _mm256_extractf128_si256(as<__m256i>(x), 1), _mm256_extractf128_si256(as<__m256i>(y), 1));
            return as<V>(_mm256_insertf128_si256(_mm256_castsi128_si256(lo), hi, 1));
        }
    }
    else { // 64
        if constexpr (epi8<T> && has_avx512bw<ISA>) return as<V>(_mm512_subs_epi8(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T> && has_avx512bw<ISA>) return as<V>(_mm512_subs_epu8(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T> && has_avx512bw<ISA>) return as<V>(_mm512_subs_epi16(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T> && has_avx512bw<ISA>) return as<V>(_mm512_subs_epu16(as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu32<T>) return as<V>(_mm512_sub_epi32(_mm512_max_epu32(as<__m512i>(x), as<__m512i>(y)), as<__m512i>(y)));
        else if constexpr (epu64<T>) return as<V>(_mm512_sub_epi64(_mm512_max_epu64(as<__m512i>(x), as<__m512i>(y)), as<__m512i>(y)));
        else if constexpr (sizeof(T) >= 4) {
            const auto diff = sub_<ISA, T>(x86_tag{}, x, y);
            const auto ovf = bit_and_<ISA, T>(x86_tag{}, bit_xor_<ISA, T>(x86_tag{}, x, y), bit_xor_<ISA, T>(x86_tag{}, x, diff));
            const auto sat = add_<ISA, T>(x86_tag{}, x86s_srli_w_minus_1<ISA, T>(x), broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()));
            return x86s_select_sign<ISA, T>(ovf, sat, diff);
        }
        else {
            const auto lo = sub_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_castsi512_si256(as<__m512i>(x)), _mm512_castsi512_si256(as<__m512i>(y)));
            const auto hi = sub_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_extracti64x4_epi64(as<__m512i>(x), 1), _mm512_extracti64x4_epi64(as<__m512i>(y), 1));
            return as<V>(_mm512_inserti64x4(_mm512_castsi256_si512(lo), hi, 1));
        }
    }
}

// ============================================================================
// mul_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V mul_sat_(x86_tag, V x, V y) noexcept {
    if constexpr (std::floating_point<T>) return mul_<ISA, T>(x86_tag{}, x, y);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::mul_sat(x, y);
    else if constexpr (sizeof(V) == 16) {
        if constexpr (epu16<T>) {
            const __m128i lo = _mm_mullo_epi16(as<__m128i>(x), as<__m128i>(y));
            const __m128i hi = _mm_mulhi_epu16(as<__m128i>(x), as<__m128i>(y));
            const __m128i ovf = _mm_xor_si128(_mm_cmpeq_epi16(hi, _mm_setzero_si128()), _mm_set1_epi16(-1));
            return as<V>(_mm_or_si128(lo, ovf));
        }
        else if constexpr (epi16<T>) {
            const __m128i ax = as<__m128i>(x), ay = as<__m128i>(y);
            const __m128i lo = _mm_mullo_epi16(ax, ay);
            const __m128i hi = _mm_mulhi_epi16(ax, ay);
            const __m128i ovf = _mm_xor_si128(_mm_cmpeq_epi16(hi, _mm_srai_epi16(lo, 15)), _mm_set1_epi16(-1));
            const __m128i sat = _mm_add_epi16(_mm_srli_epi16(_mm_xor_si128(ax, ay), 15), _mm_set1_epi16(0x7FFF));
            return as<V>(select_<ISA, T>(x86_tag{}, sat, lo, ovf));
        }
        else if constexpr (epi8<T>) {
            const __m128i ax = as<__m128i>(x), ay = as<__m128i>(y), z = _mm_setzero_si128();
            const __m128i xlo = _mm_srai_epi16(_mm_unpacklo_epi8(z, ax), 8);
            const __m128i ylo = _mm_srai_epi16(_mm_unpacklo_epi8(z, ay), 8);
            const __m128i xhi = _mm_srai_epi16(_mm_unpackhi_epi8(z, ax), 8);
            const __m128i yhi = _mm_srai_epi16(_mm_unpackhi_epi8(z, ay), 8);
            return as<V>(_mm_packs_epi16(_mm_mullo_epi16(xlo, ylo), _mm_mullo_epi16(xhi, yhi)));
        }
        else if constexpr (epu8<T>) {
            const __m128i ax = as<__m128i>(x), ay = as<__m128i>(y), z = _mm_setzero_si128();
            __m128i plo = _mm_mullo_epi16(_mm_unpacklo_epi8(ax, z), _mm_unpacklo_epi8(ay, z));
            __m128i phi = _mm_mullo_epi16(_mm_unpackhi_epi8(ax, z), _mm_unpackhi_epi8(ay, z));
            const __m128i m255 = _mm_set1_epi16(0x00FF);
            const __m128i olo = _mm_xor_si128(_mm_cmpeq_epi16(_mm_srli_epi16(plo, 8), z), _mm_set1_epi16(-1));
            const __m128i ohi = _mm_xor_si128(_mm_cmpeq_epi16(_mm_srli_epi16(phi, 8), z), _mm_set1_epi16(-1));
            plo = _mm_and_si128(_mm_or_si128(plo, olo), m255);
            phi = _mm_and_si128(_mm_or_si128(phi, ohi), m255);
            return as<V>(_mm_packus_epi16(plo, phi));
        }
        else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
    }
    else if constexpr (sizeof(V) == 32 && has_avx2<ISA>) {
        if constexpr (epu16<T>) {
            const __m256i lo = _mm256_mullo_epi16(as<__m256i>(x), as<__m256i>(y));
            const __m256i hi = _mm256_mulhi_epu16(as<__m256i>(x), as<__m256i>(y));
            const __m256i ovf = _mm256_xor_si256(_mm256_cmpeq_epi16(hi, _mm256_setzero_si256()), _mm256_set1_epi16(-1));
            return as<V>(_mm256_or_si256(lo, ovf));
        }
        else if constexpr (epi16<T>) {
            const __m256i ax = as<__m256i>(x), ay = as<__m256i>(y);
            const __m256i lo = _mm256_mullo_epi16(ax, ay);
            const __m256i hi = _mm256_mulhi_epi16(ax, ay);
            const __m256i ovf = _mm256_xor_si256(_mm256_cmpeq_epi16(hi, _mm256_srai_epi16(lo, 15)), _mm256_set1_epi16(-1));
            const __m256i sat = _mm256_add_epi16(_mm256_srli_epi16(_mm256_xor_si256(ax, ay), 15), _mm256_set1_epi16(0x7FFF));
            return as<V>(_mm256_blendv_epi8(lo, sat, ovf));
        }
        else if constexpr (epi8<T>) {
            const __m256i ax = as<__m256i>(x), ay = as<__m256i>(y), z = _mm256_setzero_si256();
            const __m256i xlo = _mm256_srai_epi16(_mm256_unpacklo_epi8(z, ax), 8);
            const __m256i ylo = _mm256_srai_epi16(_mm256_unpacklo_epi8(z, ay), 8);
            const __m256i xhi = _mm256_srai_epi16(_mm256_unpackhi_epi8(z, ax), 8);
            const __m256i yhi = _mm256_srai_epi16(_mm256_unpackhi_epi8(z, ay), 8);
            // unpack/packs both operate per 128-bit lane -> lane order is preserved!
            return as<V>(_mm256_packs_epi16(_mm256_mullo_epi16(xlo, ylo), _mm256_mullo_epi16(xhi, yhi)));
        }
        else if constexpr (epu8<T>) {
            const __m256i ax = as<__m256i>(x), ay = as<__m256i>(y), z = _mm256_setzero_si256();
            const __m256i m255 = _mm256_set1_epi16(0x00FF);
            const __m256i plo = _mm256_min_epu16(_mm256_mullo_epi16(_mm256_unpacklo_epi8(ax, z), _mm256_unpacklo_epi8(ay, z)), m255);
            const __m256i phi = _mm256_min_epu16(_mm256_mullo_epi16(_mm256_unpackhi_epi8(ax, z), _mm256_unpackhi_epi8(ay, z)), m255);
            return as<V>(_mm256_packus_epi16(plo, phi));
        }
        else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (epu16<T> && has_avx512bw<ISA>) {
            const __m512i lo = _mm512_mullo_epi16(as<__m512i>(x), as<__m512i>(y));
            const __m512i hi = _mm512_mulhi_epu16(as<__m512i>(x), as<__m512i>(y));
            const __mmask32 ovf = _mm512_cmpneq_epi16_mask(hi, _mm512_setzero_si512());
            return as<V>(_mm512_mask_mov_epi16(lo, ovf, _mm512_set1_epi16(-1)));
        }
        else if constexpr (epi16<T> && has_avx512bw<ISA>) {
            const __m512i ax = as<__m512i>(x), ay = as<__m512i>(y);
            const __m512i lo = _mm512_mullo_epi16(ax, ay);
            const __m512i hi = _mm512_mulhi_epi16(ax, ay);
            const __mmask32 ovf = _mm512_cmpneq_epi16_mask(hi, _mm512_srai_epi16(lo, 15));
            const __m512i sat = _mm512_add_epi16(_mm512_srli_epi16(_mm512_xor_si512(ax, ay), 15), _mm512_set1_epi16(0x7FFF));
            return as<V>(_mm512_mask_blend_epi16(ovf, lo, sat));
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            const auto lo = mul_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_castsi512_si256(as<__m512i>(x)), _mm512_castsi512_si256(as<__m512i>(y)));
            const auto hi = mul_sat_<arch::ISA::AVX2, T>(x86_tag{}, _mm512_extracti64x4_epi64(as<__m512i>(x), 1), _mm512_extracti64x4_epi64(as<__m512i>(y), 1));
            return as<V>(_mm512_inserti64x4(_mm512_castsi256_si512(lo), hi, 1));
        }
        else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
    }
    else {
        return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::mul_sat(a, b); });
    }
}

// ============================================================================
// div_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V div_sat_(x86_tag, V x, V y) noexcept {
    if constexpr (std::floating_point<T>) return div_<ISA, T>(x86_tag{}, x, y);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::div_sat(x, y);
    else return cpu_binary_arith<ISA, T>(x, y, [](T a, T b) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, b); });
}

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(x86_tag, V x, T y) noexcept {
    return div_sat_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, y));
}

// ============================================================================
// negate_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V negate_sat_(x86_tag, V x) noexcept {
    if constexpr (std::floating_point<T>) return negate_<ISA, T>(x86_tag{}, x);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::neg_sat(x);
    else if constexpr (std::is_unsigned_v<T>) return zero_<ISA, V, T>(x86_tag{});
    else if constexpr (sizeof(T) <= 2) return sub_sat_<ISA, T>(x86_tag{}, zero_<ISA, V, T>(x86_tag{}), x);
    else {
        const V z = zero_<ISA, V, T>(x86_tag{});
        const V mn = broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::min());
        const auto is_min = equal_<ISA, T>(x86_tag{}, x, mn);
        const V neg = sub_<ISA, T>(x86_tag{}, z, x);
        // -INT_MIN == INT_MIN; INT_MIN - 1 == INT_MAX
        return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()), neg, is_min);
    }
}

// ============================================================================
// abs_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V abs_sat_(x86_tag, V x) noexcept {
    if constexpr (std::floating_point<T> || std::is_unsigned_v<T>) return abs_<ISA, T>(x86_tag{}, x);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::abs_sat(x);
    else if constexpr (sizeof(T) <= 2 && (sizeof(V) == 64 || (sizeof(V) == 32 && has_avx2<ISA>) || (sizeof(V) == 16 && has_sse41<ISA>))) {
        return vertical_max_<ISA, T>(x86_tag{}, x, negate_sat_<ISA, T>(x86_tag{}, x));
    }
    else {
        const V a = abs_<ISA, T>(x86_tag{}, x);
        const V mn = broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::min());
        const auto is_min = equal_<ISA, T>(x86_tag{}, a, mn);
        return select_<ISA, T>(x86_tag{}, broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max()), a, is_min);
    }
}

// ============================================================================
// fma_sat_ / fms_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V fma_sat_(x86_tag, V x, V y, V z) noexcept {
    if constexpr (std::floating_point<T>) return fma_<ISA, T>(x86_tag{}, x, y, z);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::fma_sat(x, y, z);
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fma_sat(a, b, c); });
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V fms_sat_(x86_tag, V x, V y, V z) noexcept {
    if constexpr (std::floating_point<T>) return fms_<ISA, T>(x86_tag{}, x, y, z);
    else if constexpr (arithmetic_type<V>) return cpu_scalar_ops<T>::fms_sat(x, y, z);
    else return cpu_ternary_arith<ISA, T>(x, y, z, [](T a, T b, T c) raze_always_inline_lambda { return cpu_scalar_ops<T>::fms_sat(a, b, c); });
}

// ============================================================================
// left_shift_sat_
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(x86_tag, V x, u32 shift) noexcept {
    if constexpr (std::floating_point<T>) return left_shift_<ISA, T>(x86_tag{}, x, shift);
    else if constexpr (arithmetic_type<V>) return cpu_shl_sat_elem(x, shift);
    else {
        if (shift == 0) return x;
        constexpr u32 W = sizeof(T) * 8;
        const V zero = zero_<ISA, V, T>(x86_tag{});
        const V vmax = broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::max());
        if constexpr (std::is_unsigned_v<T>) {
            if (shift >= W) return select_<ISA, T>(x86_tag{}, zero, vmax, equal_<ISA, T>(x86_tag{}, x, zero));
            const V max_in = broadcast_<ISA, V>(x86_tag{}, static_cast<T>(std::numeric_limits<T>::max() >> shift));
            const auto ovf = greater_<ISA, T>(x86_tag{}, x, max_in);
            return select_<ISA, T>(x86_tag{}, vmax, left_shift_<ISA, T>(x86_tag{}, x, shift), ovf);
        }
        else {
            const V vmin = broadcast_<ISA, V>(x86_tag{}, std::numeric_limits<T>::min());
            if (shift >= W) {
                V r = select_<ISA, T>(x86_tag{}, vmax, zero, greater_<ISA, T>(x86_tag{}, x, zero));
                return select_<ISA, T>(x86_tag{}, vmin, r, less_<ISA, T>(x86_tag{}, x, zero));
            }
            const T mi = static_cast<T>(std::numeric_limits<T>::max() >> shift);
            const T ni = static_cast<T>(-mi - T(1));
            V r = left_shift_<ISA, T>(x86_tag{}, x, shift);
            r = select_<ISA, T>(x86_tag{}, vmax, r, greater_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, mi)));
            r = select_<ISA, T>(x86_tag{}, vmin, r, less_<ISA, T>(x86_tag{}, x, broadcast_<ISA, V>(x86_tag{}, ni)));
            return r;
        }
    }
}

// ============================================================================
// Masked wrappers (AVX-512 native maskz/mask for add_sat_/sub_sat_/negate_sat_ where available)
// ============================================================================
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V add_sat_(x86_tag, V x, V y, M mask) noexcept {
#if RAZE_HAS_AVX512BW_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
    if constexpr (sizeof(V) == 64 && has_avx512bw<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm512_maskz_adds_epi8(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm512_maskz_adds_epu8(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm512_maskz_adds_epi16(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm512_maskz_adds_epu16(mask, as<__m512i>(x), as<__m512i>(y)));
    }
    else if constexpr (sizeof(V) == 32 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm256_maskz_adds_epi8(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm256_maskz_adds_epu8(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm256_maskz_adds_epi16(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm256_maskz_adds_epu16(mask, as<__m256i>(x), as<__m256i>(y)));
    }
    else if constexpr (sizeof(V) == 16 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm_maskz_adds_epi8(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_maskz_adds_epu8(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_maskz_adds_epi16(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_maskz_adds_epu16(mask, as<__m128i>(x), as<__m128i>(y)));
    }
#endif
    return select_<ISA, T>(x86_tag{}, add_sat_<ISA, T>(x86_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V add_sat_(x86_tag, V x, V y, M mask, V src) noexcept {
#if RAZE_HAS_AVX512BW_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
    if constexpr (sizeof(V) == 64 && has_avx512bw<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm512_mask_adds_epi8(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm512_mask_adds_epu8(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm512_mask_adds_epi16(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm512_mask_adds_epu16(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
    }
    else if constexpr (sizeof(V) == 32 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm256_mask_adds_epi8(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm256_mask_adds_epu8(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm256_mask_adds_epi16(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm256_mask_adds_epu16(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
    }
    else if constexpr (sizeof(V) == 16 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm_mask_adds_epi8(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_mask_adds_epu8(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_mask_adds_epi16(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_mask_adds_epu16(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
    }
#endif
    return select_<ISA, T>(x86_tag{}, add_sat_<ISA, T>(x86_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sub_sat_(x86_tag, V x, V y, M mask) noexcept {
#if RAZE_HAS_AVX512BW_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
    if constexpr (sizeof(V) == 64 && has_avx512bw<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm512_maskz_subs_epi8(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm512_maskz_subs_epu8(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm512_maskz_subs_epi16(mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm512_maskz_subs_epu16(mask, as<__m512i>(x), as<__m512i>(y)));
    }
    else if constexpr (sizeof(V) == 32 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm256_maskz_subs_epi8(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm256_maskz_subs_epu8(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm256_maskz_subs_epi16(mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm256_maskz_subs_epu16(mask, as<__m256i>(x), as<__m256i>(y)));
    }
    else if constexpr (sizeof(V) == 16 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm_maskz_subs_epi8(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_maskz_subs_epu8(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_maskz_subs_epi16(mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_maskz_subs_epu16(mask, as<__m128i>(x), as<__m128i>(y)));
    }
#endif
    return select_<ISA, T>(x86_tag{}, sub_sat_<ISA, T>(x86_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sub_sat_(x86_tag, V x, V y, M mask, V src) noexcept {
#if RAZE_HAS_AVX512BW_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
    if constexpr (sizeof(V) == 64 && has_avx512bw<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm512_mask_subs_epi8(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm512_mask_subs_epu8(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm512_mask_subs_epi16(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm512_mask_subs_epu16(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
    }
    else if constexpr (sizeof(V) == 32 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm256_mask_subs_epi8(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm256_mask_subs_epu8(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm256_mask_subs_epi16(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm256_mask_subs_epu16(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
    }
    else if constexpr (sizeof(V) == 16 && has_avx512bw<ISA> && has_avx512vl<ISA>) {
        if constexpr (epi8<T>) return as<V>(_mm_mask_subs_epi8(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu8<T>) return as<V>(_mm_mask_subs_epu8(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epi16<T>) return as<V>(_mm_mask_subs_epi16(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
        else if constexpr (epu16<T>) return as<V>(_mm_mask_subs_epu16(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
    }
#endif
    return select_<ISA, T>(x86_tag{}, sub_sat_<ISA, T>(x86_tag{}, x, y), src, mask);
}

#define RAZE_X86_SAT_MASK_B(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, M mask) noexcept {                                \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y), mask);                                   \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, M mask, V src) noexcept {                         \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y), src, mask);                              \
}

#define RAZE_X86_SAT_MASK_U(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask) noexcept {                                     \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), mask);                                      \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, M mask, V src) noexcept {                              \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x), src, mask);                                 \
}

#define RAZE_X86_SAT_MASK_T(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, V z, M mask) noexcept {                           \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y, z), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(x86_tag, V x, V y, V z, M mask, V src) noexcept {                    \
    return select_<ISA, T>(x86_tag{}, NAME<ISA, T>(x86_tag{}, x, y, z), src, mask);                           \
}

RAZE_X86_SAT_MASK_B(mul_sat_)
RAZE_X86_SAT_MASK_B(div_sat_)
RAZE_X86_SAT_MASK_U(negate_sat_)
RAZE_X86_SAT_MASK_U(abs_sat_)
RAZE_X86_SAT_MASK_T(fma_sat_)
RAZE_X86_SAT_MASK_T(fms_sat_)

template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(x86_tag, V x, T y, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, div_sat_<ISA, T>(x86_tag{}, x, y), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(x86_tag, V x, T y, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, div_sat_<ISA, T>(x86_tag{}, x, y), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(x86_tag, V x, u32 shift, M mask) noexcept {
    return select_<ISA, T>(x86_tag{}, left_shift_sat_<ISA, T>(x86_tag{}, x, shift), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(x86_tag, V x, u32 shift, M mask, V src) noexcept {
    return select_<ISA, T>(x86_tag{}, left_shift_sat_<ISA, T>(x86_tag{}, x, shift), src, mask);
}

#undef RAZE_X86_SAT_MASK_B
#undef RAZE_X86_SAT_MASK_U
#undef RAZE_X86_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
