#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_SUB_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>
#include <src/raze/vx/hw/x86/merge/Select.h>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V sub_(V x, V y) noexcept {
	if constexpr (sizeof(V) == 16) {
		if constexpr (epi64<T> || epu64<T>) return as<V>(_mm_sub_epi64(as<__m128i>(x), as<__m128i>(y)));
		else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm_sub_epi32(as<__m128i>(x), as<__m128i>(y)));
		else if constexpr (epi16<T> || epu16<T>) return as<V>(_mm_sub_epi16(as<__m128i>(x), as<__m128i>(y)));
		else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm_sub_epi8(as<__m128i>(x), as<__m128i>(y)));
		else if constexpr (ps<T>) return as<V>(_mm_sub_ps(as<__m128>(x), as<__m128>(y)));
		else if constexpr (pd<T>) return as<V>(_mm_sub_pd(as<__m128d>(x), as<__m128d>(y)));
	}
	else if constexpr (sizeof(V) == 32) {
		if constexpr (ps<T>) return as<V>(_mm256_sub_ps(as<__m256>(x), as<__m256>(y)));
		else if constexpr (pd<T>) return as<V>(_mm256_sub_pd(as<__m256d>(x), as<__m256d>(y)));
		else if constexpr (has_avx2<ISA>) {
			if constexpr (epi64<T> || epu64<T>) return as<V>(_mm256_sub_epi64(as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm256_sub_epi32(as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (epi16<T> || epu16<T>) return as<V>(_mm256_sub_epi16(as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm256_sub_epi8(as<__m256i>(x), as<__m256i>(y)));
		}
		else {
			const auto low = sub_<arch::ISA::SSE42, T>(as<__m128i>(x), as<__m128i>(y));
			const auto high = sub_<arch::ISA::SSE42, T>(
				_mm256_extractf128_si256(as<__m256i>(x), 1), _mm256_extractf128_si256(as<__m256i>(y), 1));

			return as<V>(_mm256_insertf128_si256(as<__m256i>(low), high, 1));
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (pd<T>) return as<V>(_mm512_sub_pd(as<__m512d>(x), as<__m512d>(y)));
		else if constexpr (ps<T>) return as<V>(_mm512_sub_ps(as<__m512>(x), as<__m512>(y)));
		else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm512_sub_epi32(as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (epi64<T> || epu64<T>) return as<V>(_mm512_sub_epi64(as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi8<T> || epu8<T>) return as<V>(_mm512_sub_epi8(as<__m512i>(x), as<__m512i>(y)));
			else if constexpr (epi16<T> || epu16<T>) return as<V>(_mm512_sub_epi16(as<__m512i>(x), as<__m512i>(y)));
		}
		else {
			const auto low = sub_<arch::ISA::AVX2, T>(as<__m256i>(x), as<__m256i>(y));
			const auto high = sub_<arch::ISA::AVX2, T>(
				_mm512_extracti64x4_epi64(as<__m512i>(x), 1), _mm512_extracti64x4_epi64(as<__m512i>(y), 1));

			return as<V>(_mm512_inserti64x4(as<__m512i>(low), high, 1));
		}
	}
	else {
		return x - y;
	}
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type	M>
raze_nodiscard raze_always_inline V sub_(V x, V y, M mask) noexcept {
	if constexpr (sizeof(V) == 16) {
		if constexpr (has_avx512vl<ISA>) {
			if constexpr (epi64<T> || epu64<T>) return as<V>(_mm_maskz_sub_epi64(mask, as<__m128i>(x), as<__m128i>(y)));
			else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm_maskz_sub_epi32(mask, as<__m128i>(x), as<__m128i>(y)));
			else if constexpr (ps<T>) return as<V>(_mm_maskz_sub_ps(mask, as<__m128>(x), as<__m128>(y)));
			else if constexpr (pd<T>) return as<V>(_mm_maskz_sub_pd(mask, as<__m128d>(x), as<__m128d>(y)));
			else if constexpr (has_avx512bw<ISA>) {
				if constexpr (epi16<T> || epu16<T>) return as<V>(_mm_maskz_sub_epi16(mask, as<__m128i>(x), as<__m128i>(y)));
				else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm_maskz_sub_epi8(mask, as<__m128i>(x), as<__m128i>(y)));
			}
		}
	}
	else if constexpr (sizeof(V) == 32) {
		if constexpr (has_avx512vl<ISA>) {
			if constexpr (epi64<T> || epu64<T>) return as<V>(_mm256_maskz_sub_epi64(mask, as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm256_maskz_sub_epi32(mask, as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (ps<T>) return as<V>(_mm256_maskz_sub_ps(mask, as<__m256>(x), as<__m256>(y)));
			else if constexpr (pd<T>) return as<V>(_mm256_maskz_sub_pd(mask, as<__m256d>(x), as<__m256d>(y)));
			else if constexpr (has_avx512bw<ISA>) {
				if constexpr (epi16<T> || epu16<T>) return as<V>(_mm256_maskz_sub_epi16(mask, as<__m256i>(x), as<__m256i>(y)));
				else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm256_maskz_sub_epi8(mask, as<__m256i>(x), as<__m256i>(y)));
			}
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (epi64<T> || epu64<T>) return as<V>(_mm512_maskz_sub_epi64(mask, as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm512_maskz_sub_epi32(mask, as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (ps<T>) return as<V>(_mm512_maskz_sub_ps(mask, as<__m512>(x), as<__m512>(y)));
		else if constexpr (pd<T>) return as<V>(_mm512_maskz_sub_pd(mask, as<__m512d>(x), as<__m512d>(y)));
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T> || epu16<T>) return as<V>(_mm512_maskz_sub_epi16(mask, as<__m512i>(x), as<__m512i>(y)));
			else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm512_maskz_sub_epi8(mask, as<__m512i>(x), as<__m512i>(y)));
		}

	}

	return select_<ISA, T>(sub_<ISA, T>(x, y), mask);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sub_(V x, V y, M mask, V src) noexcept {
	if constexpr (sizeof(V) == 16) {
		if constexpr (has_avx512vl<ISA>) {
			if constexpr (epi64<T> || epu64<T>) return as<V>(_mm_mask_sub_epi64(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
			else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm_mask_sub_epi32(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
			else if constexpr (ps<T>) return as<V>(_mm_mask_sub_ps(as<__m128>(src), mask, as<__m128>(x), as<__m128>(y)));
			else if constexpr (pd<T>) return as<V>(_mm_mask_sub_pd(as<__m128d>(src), mask, as<__m128d>(x), as<__m128d>(y)));
			else if constexpr (has_avx512bw<ISA>) {
				if constexpr (epi16<T> || epu16<T>) return as<V>(_mm_mask_sub_epi16(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
				else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm_mask_sub_epi8(as<__m128i>(src), mask, as<__m128i>(x), as<__m128i>(y)));
			}
		}
	}
	else if constexpr (sizeof(V) == 32) {
		if constexpr (has_avx512vl<ISA>) {
			if constexpr (epi64<T> || epu64<T>) return as<V>(_mm256_mask_sub_epi64(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm256_mask_sub_epi32(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
			else if constexpr (ps<T>) return as<V>(_mm256_mask_sub_ps(as<__m256>(src), mask, as<__m256>(x), as<__m256>(y)));
			else if constexpr (pd<T>) return as<V>(_mm256_mask_sub_pd(as<__m256d>(src), mask, as<__m256d>(x), as<__m256d>(y)));
			else if constexpr (has_avx512bw<ISA>) {
				if constexpr (epi16<T> || epu16<T>) return as<V>(_mm256_mask_sub_epi16(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
				else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm256_mask_sub_epi8(as<__m256i>(src), mask, as<__m256i>(x), as<__m256i>(y)));
			}
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (epi64<T> || epu64<T>) return as<V>(_mm512_mask_sub_epi64(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (epi32<T> || epu32<T>) return as<V>(_mm512_mask_sub_epi32(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
		else if constexpr (ps<T>) return as<V>(_mm512_mask_sub_ps(as<__m512>(src), mask, as<__m512>(x), as<__m512>(y)));
		else if constexpr (pd<T>) return as<V>(_mm512_mask_sub_pd(as<__m512d>(src), mask, as<__m512d>(x), as<__m512d>(y)));
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T> || epu16<T>) return as<V>(_mm512_mask_sub_epi16(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
			else if constexpr (epi8<T> || epu8<T>) return as<V>(_mm512_mask_sub_epi8(as<__m512i>(src), mask, as<__m512i>(x), as<__m512i>(y)));
		}
	}

	return select_<ISA, T>(sub_<ISA, T>(x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
