#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_LESSEQUAL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/compare/Less.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline auto less_equal_(V x, V y) noexcept {
    if constexpr (sizeof(V) == 16) {
        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_pd_mask(x, y, _CMP_LE_OQ);
            else return _mm_cmple_pd(x, y);
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm_cmp_ps_mask(x, y, _CMP_LE_OQ);
            else return _mm_cmple_ps(x, y);
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (epi64<T>) return _mm_cmple_epi64_mask(x, y);
            else if constexpr (epu64<T>) return _mm_cmple_epu64_mask(x, y);
            else if constexpr (epi32<T>) return _mm_cmple_epi32_mask(x, y);
            else if constexpr (epu32<T>) return _mm_cmple_epu32_mask(x, y);
            else if constexpr (has_avx512bw<ISA>) {
                if constexpr (epi16<T>) return _mm_cmple_epi16_mask(x, y);
                else if constexpr (epu16<T>) return _mm_cmple_epu16_mask(x, y);
                else if constexpr (epi8<T>) return _mm_cmple_epi8_mask(x, y);
                else if constexpr (epu8<T>) return _mm_cmple_epu8_mask(x, y);
            }
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (pd<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_pd_mask(x, y, _CMP_LE_OQ);
            else return _mm256_cmp_pd(x, y, _CMP_LE_OQ);
        }
        else if constexpr (ps<T>) {
            if constexpr (has_avx512vl<ISA>) return _mm256_cmp_ps_mask(x, y, _CMP_LE_OQ);
            else return _mm256_cmp_ps(x, y, _CMP_LE_OQ);
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (epi64<T>) return _mm256_cmple_epi64_mask(x, y);
            else if constexpr (epu64<T>) return _mm256_cmple_epu64_mask(x, y);
            else if constexpr (epi32<T>) return _mm256_cmple_epi32_mask(x, y);
            else if constexpr (epu32<T>) return _mm256_cmple_epu32_mask(x, y);
            else if constexpr (has_avx512bw<ISA>) {
                if constexpr (epi16<T>) return _mm256_cmple_epi16_mask(x, y);
                else if constexpr (epu16<T>) return _mm256_cmple_epu16_mask(x, y);
                else if constexpr (epi8<T>) return _mm256_cmple_epi8_mask(x, y);
                else if constexpr (epu8<T>) return _mm256_cmple_epu8_mask(x, y);
            }
        }
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (pd<T>) return _mm512_cmple_pd_mask(x, y);
        else if constexpr (ps<T>) return _mm512_cmple_ps_mask(x, y);
        else if constexpr (epi64<T>) return _mm512_cmple_epi64_mask(x, y);
        else if constexpr (epu64<T>) return _mm512_cmple_epu64_mask(x, y);
        else if constexpr (epi32<T>) return _mm512_cmple_epi32_mask(x, y);
        else if constexpr (epu32<T>) return _mm512_cmple_epu32_mask(x, y);
        else if constexpr (has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm512_cmple_epi16_mask(x, y);
            else if constexpr (epu16<T>) return _mm512_cmple_epu16_mask(x, y);
            else if constexpr (epi8<T>) return _mm512_cmple_epi8_mask(x, y);
            else if constexpr (epu8<T>) return _mm512_cmple_epu8_mask(x, y);
        }
    }
    
    if constexpr (arithmetic_type<V>) return x <= y;
    else return bit_not_<ISA, T>(less_<ISA, T>(y, x));
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_always_inline auto less_equal_(V x, V y, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
        if constexpr (epi64<T>) return _mm_mask_cmple_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm_mask_cmple_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm_mask_cmple_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm_mask_cmple_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm_mask_cmple_epi16_mask(mask, x, y);
            else return _mm_mask_cmple_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm_mask_cmple_epi8_mask(mask, x, y);
            else return _mm_mask_cmple_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm_mask_cmp_pd_mask(mask, x, y, _CMP_LE_OQ);
        else if constexpr (ps<T>) return _mm_mask_cmp_ps_mask(mask, x, y, _CMP_LE_OQ);
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
        if constexpr (epi64<T>) return _mm256_mask_cmple_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm256_mask_cmple_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm256_mask_cmple_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm256_mask_cmple_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm256_mask_cmple_epi16_mask(mask, x, y);
            else return _mm256_mask_cmple_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm256_mask_cmple_epi8_mask(mask, x, y);
            else return _mm256_mask_cmple_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm256_mask_cmp_pd_mask(mask, x, y, _CMP_LE_OQ);
        else if constexpr (ps<T>) return _mm256_mask_cmp_ps_mask(mask, x, y, _CMP_LE_OQ);
    }
    else if constexpr (sizeof(V) == 64 && has_avx512f<ISA>) {
        if constexpr (epi64<T>) return _mm512_mask_cmple_epi64_mask(mask, x, y);
        else if constexpr (epu64<T>) return _mm512_mask_cmple_epu64_mask(mask, x, y);
        else if constexpr (epi32<T>) return _mm512_mask_cmple_epi32_mask(mask, x, y);
        else if constexpr (epu32<T>) return _mm512_mask_cmple_epu32_mask(mask, x, y);
        else if constexpr ((epi16<T> || epu16<T>) && has_avx512bw<ISA>) {
            if constexpr (epi16<T>) return _mm512_mask_cmple_epi16_mask(mask, x, y);
            else return _mm512_mask_cmple_epu16_mask(mask, x, y);
        }
        else if constexpr ((epi8<T> || epu8<T>) && has_avx512bw<ISA>) {
            if constexpr (epi8<T>) return _mm512_mask_cmple_epi8_mask(mask, x, y);
            else return _mm512_mask_cmple_epu8_mask(mask, x, y);
        }
        else if constexpr (pd<T>) return _mm512_mask_cmple_pd_mask(mask, x, y);
        else if constexpr (ps<T>) return _mm512_mask_cmple_ps_mask(mask, x, y);
    }

    return mask_and_<ISA, T>(less_equal_<ISA, T>(x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
