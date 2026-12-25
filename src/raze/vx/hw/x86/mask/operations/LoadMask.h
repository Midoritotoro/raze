#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/memory/Load.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>
#include <src/raze/vx/hw/x86/access/Insert.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_always_inline M load_mask_(x86_tag, const bool* mem, Policy policy = Policy{}) noexcept {
	if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>) {
		return *mem;
	}
	else if constexpr (intrin_type<M>) {
		if constexpr (sizeof(T) == 1) {
			using IntVec = traits::deduce_simd_vector_type<i8, sizeof(M) * 8>;
			const auto raw = load_<ISA, IntVec>(x86_tag{}, mem, policy);
			if constexpr (sizeof(M) == 16)
				return as<M>(_mm_xor_si128(_mm_cmpeq_epi8(raw, _mm_setzero_si128()), _mm_set1_epi8(-1)));
			else if constexpr (sizeof(M) == 32 && has_avx2<ISA>)
				return as<M>(_mm256_xor_si256(_mm256_cmpeq_epi8(raw, _mm256_setzero_si256()), _mm256_set1_epi8(-1)));
			else
				return as<M>(negate_<ISA, i8>(x86_tag{}, raw));
		}
		else {
			__m128i raw8{};
			if constexpr (N == 8) {
				raw8 = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(mem));
			}
			else if constexpr (N == 4) {
				i32 v = 0;
				std::memcpy(&v, mem, 4);
				raw8 = _mm_cvtsi32_si128(v);
			}
			else if constexpr (N == 2) {
				u16 v = 0;
				std::memcpy(&v, mem, 2);
				raw8 = _mm_cvtsi32_si128(static_cast<i32>(v));
			}
			else if constexpr (N == 16) {
				raw8 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(mem));
			}
			else if constexpr (sizeof(M) == 64 && sizeof(T) == 2) {
				return to_vector_<ISA, M, T>(x86_tag{}, static_cast<u32>(_mm256_movemask_epi8(
					_mm256_xor_si256(_mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(mem)),
						_mm256_setzero_si256()), _mm256_set1_epi8(-1)))));
			}
			else {
				alignas(16) u8 buf[16]{};
				std::memcpy(buf, mem, N);
				raw8 = _mm_load_si128(reinterpret_cast<const __m128i*>(buf));
			}

			const auto nz8 = _mm_xor_si128(_mm_cmpeq_epi8(raw8, _mm_setzero_si128()), _mm_set1_epi8(-1));

			if constexpr (sizeof(M) == 16) {
				if constexpr (has_sse41<ISA>) {
					if constexpr (sizeof(T) == 2) return as<M>(_mm_cvtepi8_epi16(nz8));
					else if constexpr (sizeof(T) == 4) return as<M>(_mm_cvtepi8_epi32(nz8));
					else return as<M>(_mm_cvtepi8_epi64(nz8));
				}
				else {
					if constexpr (sizeof(T) == 2) return as<M>(_mm_unpacklo_epi8(nz8, nz8));
					else if constexpr (sizeof(T) == 4) {
						const auto w16 = _mm_unpacklo_epi8(nz8, nz8);
						return as<M>(_mm_unpacklo_epi16(w16, w16));
					}
					else {
						const auto w16 = _mm_unpacklo_epi8(nz8, nz8);
						const auto w32 = _mm_unpacklo_epi16(w16, w16);
						return as<M>(_mm_unpacklo_epi32(w32, w32));
					}
				}
			}
			else if constexpr (sizeof(M) == 32 && has_avx2<ISA>) {
				if constexpr (sizeof(T) == 2) return as<M>(_mm256_cvtepi8_epi16(nz8));
				else if constexpr (sizeof(T) == 4) return as<M>(_mm256_cvtepi8_epi32(nz8));
				else return as<M>(_mm256_cvtepi8_epi64(nz8));
			}
			else if constexpr (sizeof(M) == 64 && sizeof(T) == 2) {
				const auto raw = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(mem));
				const auto nz = _mm256_xor_si256(_mm256_cmpeq_epi8(raw, _mm256_setzero_si256()), _mm256_set1_epi8(-1));
				const auto bitmask = static_cast<u32>(_mm256_movemask_epi8(nz));
				return to_vector_<ISA, M, T>(x86_tag{}, bitmask);
			}
			else {
				const auto bitmask = _mm_movemask_epi8(nz8) & ((N >= 16) ? 0xFFFF : ((1 << N) - 1));
				return to_vector_<ISA, M, T>(x86_tag{}, bitmask);
			}
		}
	}
	else if constexpr (has_avx512bw<ISA> && N == 64) {
		using Vec = traits::deduce_simd_vector_type<i8, N * 8>;
		const auto raw = load_<ISA, Vec>(x86_tag{}, mem, policy);
		return static_cast<M>(_mm512_test_epi8_mask(raw, raw));
	}
	else if constexpr (has_avx512bw<ISA> && has_avx512vl<ISA> && (N == 16 || N == 32)) {
		using Vec = traits::deduce_simd_vector_type<i8, N * 8>;
		const auto raw = load_<ISA, Vec>(x86_tag{}, mem, policy);
		if constexpr (N == 16) return static_cast<M>(_mm_test_epi8_mask(raw, raw));
		else return static_cast<M>(_mm256_test_epi8_mask(raw, raw));
	}
	else if constexpr ((N == 16 && has_sse2<ISA>) || (N == 32 && has_avx2<ISA>)) {
		using Vec = traits::deduce_simd_vector_type<i8, N * 8>;
		const auto raw = load_<ISA, Vec>(x86_tag{}, mem, policy);
		if constexpr (N == 16)
			return static_cast<M>(_mm_movemask_epi8(_mm_xor_si128(_mm_cmpeq_epi8(raw, _mm_setzero_si128()), _mm_set1_epi8(-1))));
		else
			return static_cast<M>(_mm256_movemask_epi8(_mm256_xor_si256(_mm256_cmpeq_epi8(raw, _mm256_setzero_si256()), _mm256_set1_epi8(-1))));
	}
	else if constexpr (N <= 16 && has_sse2<ISA>) {
		__m128i raw8{};
		if constexpr (N == 8) raw8 = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(mem));
		else if constexpr (N == 4) { i32 v = 0; std::memcpy(&v, mem, 4); raw8 = _mm_cvtsi32_si128(v); }
		else if constexpr (N == 2) { u16 v = 0; std::memcpy(&v, mem, 2); raw8 = _mm_cvtsi32_si128(static_cast<i32>(v)); }
		else { alignas(16) u8 buf[16]{}; std::memcpy(buf, mem, N); raw8 = _mm_load_si128(reinterpret_cast<const __m128i*>(buf)); }
		const auto nz8 = _mm_xor_si128(_mm_cmpeq_epi8(raw8, _mm_setzero_si128()), _mm_set1_epi8(-1));
		constexpr u32 keep = (N == 16) ? 0xFFFFu : ((1u << N) - 1u);
		return static_cast<M>(_mm_movemask_epi8(nz8) & keep);
	}
	else {
		M mask = 0;
		for (u32 i = 0; i < N; ++i)
			if (mem[i])
				mask |= static_cast<M>(M(1) << i);
		return mask;
	}
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
