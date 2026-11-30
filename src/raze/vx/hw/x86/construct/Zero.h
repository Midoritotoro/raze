#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_CONSTRUCT_ZERO_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/merge/Select.h>

__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_always_inline V zero_() noexcept {
	if constexpr (std::is_same_v<V, __m128i>) return _mm_setzero_si128();
	else if constexpr (std::is_same_v<V, __m128d>) return _mm_setzero_pd();
	else if constexpr (std::is_same_v<V, __m128>) return _mm_setzero_ps();
	else if constexpr (std::is_same_v<V, __m256i>) return _mm256_setzero_si256();
	else if constexpr (std::is_same_v<V, __m256d>) return _mm256_setzero_pd();
	else if constexpr (std::is_same_v<V, __m256>) return _mm256_setzero_ps();
	else if constexpr (std::is_same_v<V, __m512i>) return _mm512_setzero_si512();
	else if constexpr (std::is_same_v<V, __m512d>) return _mm512_setzero_pd();
	else if constexpr (std::is_same_v<V, __m512>) return _mm512_setzero_ps();
	else return 0;
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type Mask>
raze_always_inline V zero_(Mask mask) noexcept {
	return select_<ISA, T>(zero_<ISA, V, T>(), mask);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type Mask>
raze_always_inline V zero_(Mask mask, V src) noexcept {
	return select_<ISA, T>(zero_<ISA, V, T>(), src, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
