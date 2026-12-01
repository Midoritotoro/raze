#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_EQUAL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline auto equal_(V x, V y) noexcept {
    if constexpr (sizeof(V) == 16) {
        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_pd_mask(x, y, _CMP_EQ_OQ);
            else return as<V>(_mm_cmpeq_pd(as<__m128d>(x), as<__m128d>(y)));
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_ps_mask(x, y, _CMP_EQ_OQ);
            else return as<V>(_mm_cmpeq_ps(as<__m128>(x), as<__m128>(y)));
        }
        else if constexpr (epi64<T> || epu64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmpeq_epi64_mask(x, y);
            else if constexpr (has_sse41<ISA>) return _mm_cmpeq_epi64(x, y);
            else {
                const auto equal_mask = _mm_cmpeq_epi32(x, y);
                return _mm_and_si128(equal_mask, _mm_shuffle_epi32(equal_mask, 0xB1));
            }
        }
        else if constexpr (epi32<T> || epu32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmpeq_epi32_mask(x, y);
            else return _mm_cmpeq_epi32(x, y);
        }
        else if constexpr (epi16<T> || epu16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmpeq_epi16_mask(x, y);
            else return _mm_cmpeq_epi16(x, y);
        }
        else if constexpr (epi8<T> || epu8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm_cmpeq_epi8_mask(x, y);
            else return _mm_cmpeq_epi8(x, y);
        }
    }
    else if constexpr (sizeof(V) == 32) {
        auto fallback_avx = [] (auto a, auto b) raze_always_inline_lambda {
            const auto low = equal_<arch::ISA::SSE42, T>(as<__m128i>(a), as<__m128i>(b));
            const auto high = equal_<arch::ISA::SSE42, T>(_mm256_extractf128_si256(as<__m256i>(a), 1),
                _mm256_extractf128_si256(as<__m256i>(b), 1));

            return as<V>(_mm256_insertf128_si256(as<__m256i>(low), high, 1));
        };

        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_pd_mask(x, y, _CMP_EQ_OQ);
            else return _mm256_cmp_pd(x, y, _CMP_EQ_OQ);
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_ps_mask(x, y, _CMP_EQ_OQ);
            else return _mm256_cmp_ps(x, y, _CMP_EQ_OQ);
        }
        else if constexpr (epi64<T> || epu64<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmpeq_epi64_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpeq_epi64(x, y);
            else return fallback_avx(x, y);
        }
        else if constexpr (epi32<T> || epu32<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmpeq_epi32_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpeq_epi32(x, y);
            else return fallback_avx(x, y);
        }
        else if constexpr (epi16<T> || epu16<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmpeq_epi16_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpeq_epi16(x, y);
            else return fallback_avx(x, y);
        }
        else if constexpr (epi8<T> || epu8<T>) {
            if constexpr (has_avx512vl<ISA> && has_avx512bw<ISA>) return _mm256_cmpeq_epi8_mask(x, y);
            else if constexpr (has_avx2<ISA>) return _mm256_cmpeq_epi8(x, y);
            else return fallback_avx(x, y);
        }
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (pd<T>) return _mm512_cmpeq_pd_mask(x, y);
        else if constexpr (ps<T>) return _mm512_cmpeq_ps_mask(x, y);
        else if constexpr (epi64<T> || epu64<T>) return _mm512_cmpeq_epi64_mask(x, y);
        else if constexpr (epi32<T> || epu32<T>) return _mm512_cmpeq_epi32_mask(x, y);
        else if constexpr (has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm512_cmpeq_epi16_mask(x, y);
            else if constexpr (epu16<T>) return _mm512_cmpeq_epu16_mask(x, y);
            else if constexpr (epi8<T>) return _mm512_cmpeq_epi8_mask(x, y);
            else if constexpr (epu8<T>) return _mm512_cmpeq_epu8_mask(x, y);
        }
        else {
            const auto low = equal_<arch::ISA::AVX2, T>(as<__m256i>(x), as<__m256i>(y));
            const auto high = equal_<arch::ISA::AVX2, T>(_mm512_extracti64x4_epi64(as<__m512i>(x), 1),
                _mm512_extracti64x4_epi64(as<__m512i>(y), 1));

            return as<V>(_mm512_inserti64x4(as<__m512i>(low), high, 1));
        }
    }
    else {
        return x == y;
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_always_inline auto equal_(V x, V y, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
        if constexpr (epi64<T> || epu64<T>) return _mm_mask_cmpeq_epi64_mask(mask, x, y);
        else if constexpr (epi32<T> || epu32<T>) return _mm_mask_cmpeq_epi32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) return _mm_mask_cmpeq_epi16_mask(mask, x, y);
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) return _mm_mask_cmpeq_epi8_mask(mask, x, y);
        else if constexpr (pd<T>) return _mm_mask_cmp_pd_mask(mask, x, y, _CMP_EQ_OQ);
        else if constexpr (ps<T>) return _mm_mask_cmp_ps_mask(mask, x, y, _CMP_EQ_OQ);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
        if constexpr (epi64<T> || epu64<T>) return _mm256_mask_cmpeq_epi64_mask(mask, x, y);
        else if constexpr (epi32<T> || epu32<T>) return _mm256_mask_cmpeq_epi32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) return _mm256_mask_cmpeq_epi16_mask(mask, x, y);
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) return _mm256_mask_cmpeq_epi8_mask(mask, x, y);
        else if constexpr (pd<T>) return _mm256_mask_cmp_pd_mask(mask, x, y, _CMP_EQ_OQ);
        else if constexpr (ps<T>) return _mm256_mask_cmp_ps_mask(mask, x, y, _CMP_EQ_OQ);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512f<ISA>) {
        if constexpr (epi64<T> || epu64<T>) return _mm512_mask_cmpeq_epi64_mask(mask, x, y);
        else if constexpr (epi32<T> || epu32<T>) return _mm512_mask_cmpeq_epi32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) return _mm512_mask_cmpeq_epi16_mask(mask, x, y);
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) return _mm512_mask_cmpeq_epi8_mask(mask, x, y);
        else if constexpr (pd<T>) return _mm512_mask_cmp_pd_mask(mask, x, y, _CMP_EQ_OQ);
        else if constexpr (ps<T>) return _mm512_mask_cmp_ps_mask(mask, x, y, _CMP_EQ_OQ);
    }

    return mask_and_<ISA, T>(equal_<ISA, T>(x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
