#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMS_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/arithmetic/Mul.h>
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <cmath>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V fnms_(x86_tag, V x, V y, V z) noexcept {
#if RAZE_HAS_FMA3_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
	if constexpr (sizeof(V) == 16 && has_fma3<ISA>) {
		if constexpr (pd<T>) return _mm_fnmsub_pd(x, y, z);
		else if constexpr (ps<T>) return _mm_fnmsub_ps(x, y, z);
	}
	else if constexpr (sizeof(V) == 32 && has_fma3<ISA>) {
		if constexpr (pd<T>) return _mm256_fnmsub_pd(x, y, z);
		else if constexpr (ps<T>) return _mm256_fnmsub_ps(x, y, z);
	}
	else
#endif
	if constexpr (sizeof(V) == 64) {
		if constexpr (pd<T>) return _mm512_fnmsub_pd(x, y, z);
		else if constexpr (ps<T>) return _mm512_fnmsub_ps(x, y, z);
	}
	else if constexpr (arithmetic_type<V> && std::floating_point<T> && has_fma3<ISA>) {
		return std::fma(-x, y, -z);
	}

	return sub_<ISA, T>(x86_tag{}, negate_<ISA, T>(x86_tag{}, mul_<ISA, T>(x86_tag{}, x, y)), z);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V fnms_(x86_tag, V x, V y, V z, M mask) noexcept {
#if RAZE_HAS_AVX512F_SUPPORT || defined(RAZE_TARGET_NAMESPACE) || defined(raze_cpp_msvc_only)
	if constexpr (sizeof(V) == 64 && has_avx512f<ISA>) {
		if constexpr (pd<T>) return _mm512_maskz_fnmsub_pd(mask, x, y, z);
		else if constexpr (ps<T>) return _mm512_maskz_fnmsub_ps(mask, x, y, z);
	}
	else if constexpr (sizeof(V) == 32 && has_avx512vl<ISA>) {
		if constexpr (pd<T>) return _mm256_maskz_fnmsub_pd(mask, x, y, z);
		else if constexpr (ps<T>) return _mm256_maskz_fnmsub_ps(mask, x, y, z);
	}
	else if constexpr (sizeof(V) == 16 && has_avx512vl<ISA>) {
		if constexpr (pd<T>) return _mm_maskz_fnmsub_pd(mask, x, y, z);
		else if constexpr (ps<T>) return _mm_maskz_fnmsub_ps(mask, x, y, z);
	}
#endif
	return select_<ISA, T>(x86_tag{}, fnms_<ISA, T>(x86_tag{}, x, y, z), mask);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V fnms_(x86_tag, V x, V y, V z, M mask, V src) noexcept {
	return select_<ISA, T>(x86_tag{}, fnms_<ISA, T>(x86_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
