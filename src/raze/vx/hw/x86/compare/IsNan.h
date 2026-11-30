#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_ISNAN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>
#include <raze/math/BitCast.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto is_nan_(V x) noexcept {
    if constexpr (sizeof(V) == 16) {
        if constexpr (has_avx512vl<ISA> && has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm_fpclass_pd_mask(as<__m128d>(x), 0x81);
            else if constexpr (ps<T>) return _mm_fpclass_ps_mask(as<__m128>(x), 0x81);
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (pd<T>) return _mm_cmp_pd_mask(as<__m128d>(x), as<__m128d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm_cmp_ps_mask(as<__m128>(x), as<__m128>(x), _CMP_UNORD_Q);
        }
        else {
            if constexpr (pd<T>) return _mm_cmpunord_pd(as<__m128d>(x), as<__m128d>(x));
            else if constexpr (ps<T>) return _mm_cmpunord_ps(as<__m128>(x), as<__m128>(x));
        }
    }
    else if constexpr (sizeof(V) == 32) {
        if constexpr (has_avx512vl<ISA> && has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm256_fpclass_pd_mask(as<__m256d>(x), 0x81);
            else if constexpr (ps<T>) return _mm256_fpclass_ps_mask(as<__m256>(x), 0x81);
        }
        else if constexpr (has_avx512vl<ISA>) {
            if constexpr (pd<T>) return _mm256_cmp_pd_mask(as<__m256d>(x), as<__m256d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm256_cmp_ps_mask(as<__m256>(x), as<__m256>(x), _CMP_UNORD_Q);
        }
        else {
            if constexpr (pd<T>) return _mm256_cmp_pd(as<__m256d>(x), as<__m256d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm256_cmp_ps(as<__m256>(x), as<__m256>(x), _CMP_UNORD_Q);
        }
    }
    else if constexpr (sizeof(V) == 64) {
        if constexpr (has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm512_fpclass_pd_mask(as<__m512d>(x), 0x81);
            else if constexpr (ps<T>) return _mm512_fpclass_ps_mask(as<__m512>(x), 0x81);
        }
        else {
            if constexpr (pd<T>) return _mm512_cmp_pd_mask(as<__m512d>(x), as<__m512d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm512_cmp_ps_mask(as<__m512>(x), as<__m512>(x), _CMP_UNORD_Q);
        }
    }
    else {
        if constexpr (pd<T>) return (math::bit_cast<u64>(x) & 0x7FFFFFFFFFFFFFFFull) > 0x7FF0000000000000ull;
        else return (math::bit_cast<u32>(x) & 0x7FFFFFFFu) > 0x7F800000u;
    }
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_nodiscard raze_always_inline auto is_nan_(V x, Mask mask) noexcept {
    if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
        if constexpr (has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm_mask_fpclass_pd_mask(mask, as<__m128d>(x), 0x81);
            else if constexpr (ps<T>) return _mm_mask_fpclass_ps_mask(mask, as<__m128>(x), 0x81);
        }
        else {
            if constexpr (pd<T>) return _mm_mask_cmp_pd_mask(mask, as<__m128d>(x), as<__m128d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm_mask_cmp_ps_mask(mask, as<__m128>(x), as<__m128>(x), _CMP_UNORD_Q);
        }
    }
    else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
        if constexpr (has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm256_mask_fpclass_pd_mask(mask, as<__m256d>(x), 0x81);
            else if constexpr (ps<T>) return _mm256_mask_fpclass_ps_mask(mask, as<__m256>(x), 0x81);
        }
        else {
            if constexpr (pd<T>) return _mm256_mask_cmp_pd_mask(mask, as<__m256d>(x), as<__m256d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm256_mask_cmp_ps_mask(mask, as<__m256>(x), as<__m256>(x), _CMP_UNORD_Q);
        }
    }
    else if constexpr (sizeof(V) == 64 && has_avx512f<ISA>) {
        if constexpr (has_avx512dq<ISA>) {
            if constexpr (pd<T>) return _mm512_mask_fpclass_pd_mask(mask, as<__m512d>(x), 0x81);
            else if constexpr (ps<T>) return _mm512_mask_fpclass_ps_mask(mask, as<__m512>(x), 0x81);
        }
        else {
            if constexpr (pd<T>) return _mm512_mask_cmp_pd_mask(mask, as<__m512d>(x), as<__m512d>(x), _CMP_UNORD_Q);
            else if constexpr (ps<T>) return _mm512_mask_cmp_ps_mask(mask, as<__m512>(x), as<__m512>(x), _CMP_UNORD_Q);
        }
    }

    return mask_and_<ISA, T>(is_nan_<ISA, T>(x), mask);
}

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
