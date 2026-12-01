#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_LESS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/bitwise/BitNot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, intrin_type V>
raze_always_inline auto avx_less_fallback_(V x, V y) noexcept;

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline auto less_(V x, V y) noexcept {
    if constexpr (sizeof(V) == 16) {
        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_pd_mask(x, y, _CMP_LT_OQ);
            else return _mm_cmplt_pd(x, y);
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_ps_mask(x, y, _CMP_LT_OQ);
            else return _mm_cmplt_ps(x, y);
        }
        else if constexpr (epi64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmplt_epi64_mask(x, y);
            else if constexpr (has_sse42<ISA>) return _mm_cmpgt_epi64(y, x);
            else {
                const auto difference_andnot_xor = _mm_andnot_si128(_mm_xor_si128(x, y), _mm_sub_epi64(x, y));
                const auto combined = _mm_or_si128(_mm_andnot_si128(y, x), difference_andnot_xor);
                return _mm_shuffle_epi32(_mm_srai_epi32(combined, 31), 0xF5);
            }
        }
        else if constexpr (epu64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmplt_epu64_mask(x, y);
            else if constexpr (has_sse42<ISA>) {
                const auto sign = _mm_set1_epi64x(0x8000000000000000ll);
                return _mm_cmpgt_epi64(_mm_xor_si128(y, sign), _mm_xor_si128(x, sign));
            }
            else {
                const auto sign = _mm_set1_epi32(0x80000000);

                const auto greater = _mm_cmplt_epi32(_mm_xor_si128(x, sign), _mm_xor_si128(y, sign));
                const auto equal_greater = _mm_and_si128(_mm_cmpeq_epi32(x, y), _mm_shuffle_epi32(greater, 0xA0));

                return _mm_shuffle_epi32(_mm_or_si128(greater, equal_greater), 0xF5);
            }
        }
        else if constexpr (epi32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmplt_epi32_mask(x, y);
            else return _mm_cmplt_epi32(x, y);
        }
        else if constexpr (epu32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmplt_epu32_mask(x, y);
            else {
                const auto sign = _mm_set1_epi32(0x80000000);
                return _mm_cmplt_epi32(_mm_xor_si128(x, sign), _mm_xor_si128(y, sign));
            }
        }
        else if constexpr (epi16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmplt_epi16_mask(x, y);
            else return _mm_cmplt_epi16(x, y);
        }
        else if constexpr (epu16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmplt_epu16_mask(x, y);
            else return bit_not_<arch::ISA::SSE2, T>(_mm_cmpeq_epi16(_mm_subs_epu16(as<__m128i>(y), as<__m128i>(x)), _mm_setzero_si128()));
        }
        else if constexpr (epi8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmplt_epi8_mask(x, y);
            else return _mm_cmplt_epi8(as<__m128i>(x), as<__m128i>(y));
        }
        else if constexpr (epu8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmplt_epu8_mask(x, y);
            else return bit_not_<arch::ISA::SSE2, T>(_mm_cmpeq_epi8(_mm_subs_epu8(as<__m128i>(y), as<__m128i>(x)), _mm_setzero_si128()));
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_pd_mask(x, y, _CMP_LT_OQ);
            else return _mm256_cmp_pd(x, y, _CMP_LT_OQ);
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_ps_mask(x, y, _CMP_LT_OQ);
            else return _mm256_cmp_ps(x, y, _CMP_LT_OQ);
        }
        else if constexpr (epi64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmplt_epi64_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpgt_epi64(y, x);
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epu64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmplt_epu64_mask(x, y);
            else if constexpr (has_avx2<ISA>) {
                const auto sign = _mm256_set1_epi64x(0x8000000000000000ll);
                return _mm256_cmpgt_epi64(_mm256_xor_si256(y, sign), _mm256_xor_si256(x, sign));
            }
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epi32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmplt_epi32_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpgt_epi32(y, x);
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epu32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmplt_epu32_mask(x, y);
            else if constexpr (has_avx2<ISA>) {
                const auto sign = _mm256_set1_epi32(0x80000000);
                return _mm256_cmpgt_epi32(_mm256_xor_si256(y, sign), _mm256_xor_si256(x, sign));
            }
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epi16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmplt_epi16_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpgt_epi16(y, x);
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epu16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmplt_epu16_mask(x, y);
            else if constexpr (has_avx2<ISA>) {
                const auto sign = _mm256_set1_epi16(i16(0x8000));
                return _mm256_cmpgt_epi16(_mm256_xor_si256(y, sign), _mm256_xor_si256(x, sign));
            }
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epi8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmplt_epi8_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpgt_epi8(y, x);
            else return avx_less_fallback_<T>(x, y);
        }
        else if constexpr (epu8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmplt_epu8_mask(x, y);
            else if constexpr (has_avx2<ISA>) {
                const auto sign = _mm256_set1_epi8(i8(0x80));
                return _mm256_cmpgt_epi8(_mm256_xor_si256(y, sign), _mm256_xor_si256(x, sign));
            }
            else return avx_less_fallback_<T>(x, y);
        }
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (epi64<T>) return _mm512_cmplt_epi64_mask(x, y);
        else if constexpr (epu64<T>) return _mm512_cmplt_epu64_mask(x, y);
        else if constexpr (epi32<T>) return _mm512_cmplt_epi32_mask(x, y);
        else if constexpr (epu32<T>) return _mm512_cmplt_epu32_mask(x, y);
        else if constexpr (ps<T>) return _mm512_cmplt_ps_mask(x, y);
        else if constexpr (pd<T>) return _mm512_cmplt_pd_mask(x, y);
        else if constexpr (has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm512_cmplt_epi16_mask(x, y);
            else if constexpr (epu16<T>) return _mm512_cmplt_epu16_mask(x, y);
            else if constexpr (epi8<T>) return _mm512_cmplt_epi8_mask(x, y);
            else if constexpr (epu8<T>)  return _mm512_cmplt_epu8_mask(x, y);
        }
        else {
            using Low = traits::deduce_simd_vector_type<T, raze_sizeof_in_bits(V) / 2>;

            const auto compared_low = less_<arch::ISA::AVX2, T>(as<Low>(x), as<Low>(y));
            const auto compared_high = less_<arch::ISA::AVX2, T>(as<Low>(_mm512_extracti64x4_epi64(as<__m512i>(x), 1)),
                as<Low>(_mm512_extracti64x4_epi64(as<__m512i>(y), 1)));

            return as<V>(_mm512_inserti64x4(as<__m512i>(compared_low), compared_high, 1));
        }
    }
    else {
        return x < y;
    }
}

template <arithmetic_type T, intrin_type V>
raze_always_inline auto avx_less_fallback_(V x, V y) noexcept {
    using Low = traits::deduce_simd_vector_type<T, raze_sizeof_in_bits(V) / 2>;

    const auto low = less_<arch::ISA::SSE42, T>(as<Low>(x), as<Low>(y));
    const auto high = less_<arch::ISA::SSE42, T>(as<Low>(_mm256_extractf128_si256(as<__m256i>(x), 1)),
        as<Low>(_mm256_extractf128_si256(as<__m256i>(y), 1)));

    return as<V>(_mm256_insertf128_si256(as<__m256i>(low), high, 1));
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_always_inline auto less_(V x, V y, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
        if constexpr (epi64<T>) return _mm_mask_cmplt_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm_mask_cmplt_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm_mask_cmplt_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm_mask_cmplt_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm_mask_cmplt_epi16_mask(mask, x, y);
            else return _mm_mask_cmplt_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm_mask_cmplt_epi8_mask(mask, x, y);
            else return _mm_mask_cmplt_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm_mask_cmp_pd_mask(mask, x, y, _CMP_LT_OQ);
        else if constexpr (ps<T>) return _mm_mask_cmp_ps_mask(mask, x, y, _CMP_LT_OQ);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
        if constexpr (epi64<T>) return _mm256_mask_cmplt_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm256_mask_cmplt_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm256_mask_cmplt_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm256_mask_cmplt_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm256_mask_cmplt_epi16_mask(mask, x, y);
            else return _mm256_mask_cmplt_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm256_mask_cmplt_epi8_mask(mask, x, y);
            else return _mm256_mask_cmplt_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm256_mask_cmp_pd_mask(mask, x, y, _CMP_LT_OQ);
        else if constexpr (ps<T>) return _mm256_mask_cmp_ps_mask(mask, x, y, _CMP_LT_OQ);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512f<ISA>) {
        if constexpr (epi64<T>) return _mm512_mask_cmplt_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm512_mask_cmplt_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm512_mask_cmplt_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm512_mask_cmplt_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm512_mask_cmplt_epi16_mask(mask, x, y);
            else return _mm512_mask_cmplt_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm512_mask_cmplt_epi8_mask(mask, x, y);
            else return _mm512_mask_cmplt_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm512_mask_cmp_pd_mask(mask, x, y, _CMP_LT_OQ);
        else if constexpr (ps<T>) return _mm512_mask_cmp_ps_mask(mask, x, y, _CMP_LT_OQ);
    }

    return mask_and_<ISA, T>(less_<ISA, T>(x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
