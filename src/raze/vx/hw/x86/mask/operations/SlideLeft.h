#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_SLIDELEFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_SLIDELEFT_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/x86/mask/operations/BitRightShift.h>
#include <src/raze/math/IntegralTypesConversions.h>


__RAZE_VX_NAMESPACE_BEGIN


template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M>
raze_always_inline M slide_left_(x86_tag, M x, i32 shift) noexcept {
	static constexpr auto size = static_cast<i32>(sizeof(V) / sizeof(T));
	if constexpr (intrin_type<M>)
		return mask_rshift_<ISA, static_cast<u32>(size), T>(x86_tag{}, x, shift);
	else if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>)
		return (shift == 0) ? x : false;
	else
		return (shift >= size) ? static_cast<M>(0) : static_cast<M>(x >> shift);
}

template <arch::ISA ISA, intrin_type V, arithmetic_type T, raw_mask_type M, i32 Shift>
raze_always_inline M slide_left_(x86_tag, M x, std::integral_constant<i32, Shift> shift) noexcept {
	static constexpr auto size = static_cast<i32>(sizeof(V) / sizeof(T));

	if constexpr (intrin_type<M>) {
		if constexpr (Shift <= 0) {
			return x;
		}
		else if constexpr (Shift >= size) {
			return zero_<ISA, M, T>(x86_tag{});
		}
		else if constexpr (sizeof(M) == 16) {
			return as<M>(_mm_srli_si128(as<__m128i>(x), Shift * static_cast<i32>(sizeof(T))));
		}
		else if constexpr (sizeof(M) == 32 && has_avx2<ISA>) {
			constexpr i32 shift_bytes = Shift * static_cast<i32>(sizeof(T));
			const __m256i v = as<__m256i>(x);
			const __m256i hi = _mm256_permute2x128_si256(v, v, 0x81);
			if constexpr (shift_bytes == 16)
				return as<M>(hi);
			else if constexpr (shift_bytes < 16)
				return as<M>(_mm256_alignr_epi8(hi, v, shift_bytes));
			else
				return as<M>(_mm256_srli_si256(hi, shift_bytes - 16));
		}
		else {
			return mask_rshift_<ISA, static_cast<u32>(size), T>(x86_tag{}, x, Shift);
		}
	}
	else if constexpr (std::is_same_v<std::remove_cvref_t<M>, bool>)
		return (Shift == 0) ? x : false;
	else if constexpr (Shift >= size)
		return static_cast<M>(0);
	else if constexpr (sizeof(M) == 1 && has_avx512dq<ISA>)
		return _kshiftri_mask8(x, Shift);
	else if constexpr (sizeof(M) == 2 && has_avx512f<ISA>)
		return _kshiftri_mask16(x, Shift);
	else if constexpr (sizeof(M) == 4 && has_avx512bw<ISA>)
		return _kshiftri_mask32(x, Shift);
	else if constexpr (sizeof(M) == 8 && has_avx512bw<ISA>)
		return _kshiftri_mask64(x, Shift);
	else
		return static_cast<M>(x >> Shift);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
