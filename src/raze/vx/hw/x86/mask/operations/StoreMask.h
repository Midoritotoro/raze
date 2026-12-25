#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/memory/Store.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/math/BitTest.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, raw_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(x86_tag, bool* mem, M mask, Policy policy = Policy{}) noexcept {
	using Signed = typename IntegerForSizeof<T>::Signed;

	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
		*mem = mask;
	}
	else if constexpr (intrin_type<M>) {
		if constexpr (sizeof(T) == 1) {
			store_(x86_tag{}, mem, negate_<ISA, Signed>(x86_tag{}, mask), policy);
		}
		else {
			__m128i packed8{};
			if constexpr (sizeof(M) == 16) {
				if constexpr (sizeof(T) == 2) {
					const auto ones = _mm_and_si128(as<__m128i>(mask), _mm_set1_epi16(1));
					packed8 = _mm_packus_epi16(ones, _mm_setzero_si128());
				}
				else if constexpr (sizeof(T) == 4) {
					const auto ones = _mm_and_si128(as<__m128i>(mask), _mm_set1_epi32(1));
					const auto p16 = _mm_packs_epi32(ones, _mm_setzero_si128());
					packed8 = _mm_packus_epi16(p16, _mm_setzero_si128());
				}
				else {
					const auto ones = _mm_and_si128(as<__m128i>(mask), _mm_set1_epi64x(1));
					const auto p32 = _mm_shuffle_epi32(ones, _MM_SHUFFLE(2, 0, 2, 0));
					const auto p16 = _mm_packs_epi32(p32, _mm_setzero_si128());
					packed8 = _mm_packus_epi16(p16, _mm_setzero_si128());
				}
			}
			else if constexpr (sizeof(M) == 32 && has_avx2<ISA>) {
				if constexpr (sizeof(T) == 2) {
					const auto ones = _mm256_and_si256(as<__m256i>(mask), _mm256_set1_epi16(1));
					packed8 = _mm_packus_epi16(_mm256_castsi256_si128(ones), _mm256_extracti128_si256(ones, 1));
				}
				else if constexpr (sizeof(T) == 4) {
					const auto ones = _mm256_and_si256(as<__m256i>(mask), _mm256_set1_epi32(1));
					const auto p16 = _mm_packs_epi32(_mm256_castsi256_si128(ones), _mm256_extracti128_si256(ones, 1));
					packed8 = _mm_packus_epi16(p16, _mm_setzero_si128());
				}
				else {
					const auto ones = _mm256_and_si256(as<__m256i>(mask), _mm256_set1_epi64x(1));
					const auto lo32 = _mm_shuffle_epi32(_mm256_castsi256_si128(ones), _MM_SHUFFLE(2, 0, 2, 0));
					const auto hi32 = _mm_shuffle_epi32(_mm256_extracti128_si256(ones, 1), _MM_SHUFFLE(2, 0, 2, 0));
					const auto p32 = _mm_unpacklo_epi64(lo32, hi32);
					const auto p16 = _mm_packs_epi32(p32, _mm_setzero_si128());
					packed8 = _mm_packus_epi16(p16, _mm_setzero_si128());
				}
			}
			else {
				const auto bm = to_mask_<ISA, T>(x86_tag{}, mask);
				store_mask_<ISA, N, T>(x86_tag{}, mem, bm, policy);
				return;
			}

			if constexpr (N == 16) {
				_mm_storeu_si128(reinterpret_cast<__m128i*>(mem), packed8);
			}
			else if constexpr (N == 8) {
				_mm_storel_epi64(reinterpret_cast<__m128i*>(mem), packed8);
			}
			else if constexpr (N == 4) {
				const i32 v = _mm_cvtsi128_si32(packed8);
				std::memcpy(mem, &v, 4);
			}
			else if constexpr (N == 2) {
				const u16 v = static_cast<u16>(_mm_cvtsi128_si32(packed8));
				std::memcpy(mem, &v, 2);
			}
			else {
				alignas(16) u8 buf[16];
				_mm_store_si128(reinterpret_cast<__m128i*>(buf), packed8);
				std::memcpy(mem, buf, N);
			}
		}
	}
	else if constexpr (has_avx512bw<ISA> && N == 64) {
		_mm512_storeu_si512(reinterpret_cast<__m512i*>(mem), _mm512_maskz_set1_epi8(static_cast<__mmask64>(mask), 1));
	}
	else if constexpr (has_avx512bw<ISA> && has_avx512vl<ISA> && (N == 16 || N == 32)) {
		if constexpr (N == 16)
			_mm_storeu_si128(reinterpret_cast<__m128i*>(mem), _mm_maskz_set1_epi8(static_cast<__mmask16>(mask), 1));
		else
			_mm256_storeu_si256(reinterpret_cast<__m256i*>(mem), _mm256_maskz_set1_epi8(static_cast<__mmask32>(mask), 1));
	}
	else if constexpr (N >= 16) {
		store_(x86_tag{}, mem, negate_<ISA, char>(x86_tag{}, to_vector_<ISA,
			traits::deduce_simd_vector_type<Signed, N * 8>, char>(x86_tag{}, mask)), policy);
	}
	else if constexpr (has_avx512bw<ISA> && has_avx512vl<ISA>) {
		const auto v = _mm_maskz_set1_epi8(static_cast<__mmask16>(mask), 1);
		if constexpr (N == 8) _mm_storel_epi64(reinterpret_cast<__m128i*>(mem), v);
		else if constexpr (N == 4) { const i32 x = _mm_cvtsi128_si32(v); std::memcpy(mem, &x, 4); }
		else if constexpr (N == 2) { const u16 x = static_cast<u16>(_mm_cvtsi128_si32(v)); std::memcpy(mem, &x, 2); }
		else { alignas(16) u8 buf[16]; _mm_store_si128(reinterpret_cast<__m128i*>(buf), v); std::memcpy(mem, buf, N); }
	}
	else {
		for (u32 i = 0; i < N; ++i)
			*mem++ = static_cast<bool>(math::bit_test(mask, i));
	}
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
