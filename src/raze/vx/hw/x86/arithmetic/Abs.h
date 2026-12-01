#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_ABS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/bitwise/Andnot.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V abs_(V x) noexcept {
	if constexpr (std::is_unsigned_v<T>)
		return x;

	if constexpr (sizeof(V) == 16) {
		if constexpr (epi64<T>) {
			if constexpr (has_avx512vl<ISA>) return _mm_abs_epi64(x);
			else {
				const auto sign = _mm_shuffle_epi32(_mm_srai_epi32(x, 31), 0xF5);
				return _mm_sub_epi64(_mm_xor_si128(x, sign), sign);
			}
		}
		else if constexpr (epi32<T>) {
			if constexpr (has_ssse3<ISA>) return _mm_abs_epi32(x);
			else {
				const auto sign = _mm_srai_epi32(x, 31);
				return _mm_sub_epi32(_mm_xor_si128(x, sign), sign);
			}
		}
		else if constexpr (epi16<T>) {
			if constexpr (has_ssse3<ISA>) return _mm_abs_epi16(x);
			else return _mm_max_epi16(x, _mm_sub_epi16(_mm_setzero_si128(), x));
		}
		else if constexpr (epi8<T>) {
			if constexpr (has_ssse3<ISA>) return _mm_abs_epi8(x);
			else return _mm_min_epu8(x, _mm_sub_epi8(_mm_setzero_si128(), x));
		}
		else if constexpr (ps<T>) return _mm_andnot_ps(_mm_set1_ps(-0.0f), x);
		else if constexpr (pd<T>) return _mm_andnot_pd(_mm_set1_pd(-0.0), x);
	}
	else if constexpr (sizeof(V) == 32) {
		if constexpr (pd<T>) return _mm256_andnot_pd(_mm256_set1_pd(-0.0), x);
		else if constexpr (ps<T>) return _mm256_andnot_ps(_mm256_set1_ps(-0.0f), x);
		else if constexpr (has_avx2<ISA>) {
			if constexpr (epi64<T>) {
				if constexpr (has_avx512vl<ISA>) return _mm256_abs_epi64(x);
				else {
					const auto sign = _mm256_cmpgt_epi64(_mm256_setzero_si256(), x);
					return _mm256_sub_epi64(_mm256_xor_si256(x, sign), sign);
				}
			}
			else if constexpr (epi32<T>) return _mm256_abs_epi32(x);
			else if constexpr (epi16<T>) return _mm256_abs_epi16(x);
			else if constexpr (epi8<T>) return _mm256_abs_epi8(x);
		}
		else {
			const auto low = abs_<arch::ISA::SSE42, T>(as<__m128i>(x));
			const auto high = abs_<arch::ISA::SSE42, T>(_mm256_extractf128_si256(x, 1));
			return _mm256_insertf128_si256(as<__m256i>(low), high, 1);
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (epi64<T>) return _mm512_abs_epi64(x);
		else if constexpr (epi32<T>) return _mm512_abs_epi32(x);
		else if constexpr (pd<T>) return as<V>(_mm512_andnot_si512(as<__m512i>(_mm512_set1_pd(-0.0)), as<__m512i>(x)));
		else if constexpr (ps<T>) return as<V>(_mm512_andnot_si512(as<__m512i>(_mm512_set1_ps(-0.0f)), as<__m512i>(x)));
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm512_abs_epi16(x);
			else if constexpr (epi8<T>) return _mm512_abs_epi8(x);
		}
		else {
			const auto low = abs_<arch::ISA::AVX2, T>(as<__m256i>(x));
			const auto high = abs_<arch::ISA::AVX2, T>(as<__m256i>(_mm512_extractf64x4_pd(as<__m512d>(x), 1)));
			return as<V>(_mm512_insertf64x4(as<__m512d>(low), as<__m256d>(high), 1));
		}
	}
	else {
		if constexpr (std::floating_point<T>) return bit_andnot_<ISA, T>(T(-0.0), x);
		else {
			using U = std::make_unsigned_t<T>;
			return (x < 0) ? static_cast<V>(static_cast<U>(0) - static_cast<U>(x)) : x;
		}
	}
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V abs_(V x, M mask) noexcept {
	if constexpr (std::is_unsigned_v<T>)
		return select_<ISA, T>(x, mask);
	
	if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
		if constexpr (epi64<T>) return _mm_maskz_abs_epi64(mask, x);
		else if constexpr (epi32<T>) return _mm_maskz_abs_epi32(mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm_maskz_abs_epi16(mask, x);
			else if constexpr (epi8<T>) return _mm_maskz_abs_epi8(mask, x);
		}
	}
	else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
		if constexpr (epi64<T>) return _mm256_maskz_abs_epi64(mask, x);
		else if constexpr (epi32<T>) return _mm256_maskz_abs_epi32(mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm256_maskz_abs_epi16(mask,x);
			else if constexpr (epi8<T>) return _mm256_maskz_abs_epi8(mask, x);
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (epi64<T>) return _mm512_maskz_abs_epi64(mask, x);
		else if constexpr (epi32<T>) return _mm512_maskz_abs_epi32(mask, x);
		else if constexpr (ps<T>) return _mm512_mask_abs_ps(_mm512_setzero_ps(), mask, x);
		else if constexpr (pd<T>) return _mm512_mask_abs_pd(_mm512_setzero_pd(), mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm512_maskz_abs_epi16(mask, x);
			else if constexpr (epi8<T>) return _mm512_maskz_abs_epi8(mask, x);
		}
	}
	
	return select_<ISA, T>(abs_<ISA, T>(x), mask);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V abs_(V x, M mask, V src) noexcept {
	if constexpr (std::is_unsigned_v<T>)
		return select_<ISA, T>(x, src, mask);

	if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
		if constexpr (epi64<T>) return _mm_mask_abs_epi64(src, mask, x);
		else if constexpr (epi32<T>) return _mm_mask_abs_epi32(src, mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm_mask_abs_epi16(src, mask, x);
			else if constexpr (epi8<T>) return _mm_mask_abs_epi8(src, mask, x);
		}
	}
	else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
		if constexpr (epi64<T>) return _mm256_mask_abs_epi64(src, mask, x);
		else if constexpr (epi32<T>) return _mm256_mask_abs_epi32(src, mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm256_mask_abs_epi16(src, mask, x);
			else if constexpr (epi8<T>) return _mm256_mask_abs_epi8(src, mask, x);
		}
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (epi64<T>) return _mm512_mask_abs_epi64(src, mask, x);
		else if constexpr (epi32<T>) return _mm512_mask_abs_epi32(src, mask, x);
		else if constexpr (ps<T>) return _mm512_mask_abs_ps(src, mask, x);
		else if constexpr (pd<T>) return _mm512_mask_abs_pd(src, mask, x);
		else if constexpr (has_avx512bw<ISA>) {
			if constexpr (epi16<T>) return _mm512_mask_abs_epi16(src, mask, x);
			else if constexpr (epi8<T>) return _mm512_mask_abs_epi8(src, mask, x);
		}
	}
	
	return select_<ISA, T>(abs_<ISA, T>(x), src, mask);
}

__RAZE_VX_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
