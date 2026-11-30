#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_FNMA_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/arithmetic/Mul.h>
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline V fnma_(V x, V y, V z) noexcept {
	if constexpr (sizeof(V) == 16 && has_fma3<ISA>) {
		if constexpr (pd<T>) return _mm_fnmadd_pd(x, y, z);
		else if constexpr (ps<T>) return _mm_fnmadd_ps(x, y, z);
	}
	else if constexpr (sizeof(V) == 32 && has_fma3<ISA>) {
		if constexpr (pd<T>) return _mm256_fnmadd_pd(x, y, z);
		else if constexpr (ps<T>) return _mm256_fnmadd_ps(x, y, z);
	}
	else if constexpr (sizeof(V) == 64) {
		if constexpr (pd<T>) return _mm512_fnmadd_pd(x, y, z);
		else if constexpr (ps<T>) return _mm512_fnmadd_ps(x, y, z);
	}

	return add_<ISA, T>(negate_<ISA, T>(mul_<ISA, T>(x, y)), z);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V fnma_(V x, V y, V z, M mask) noexcept {
	return select_<ISA, T>(fnma_<ISA, T>(x, y, z), mask);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline V fnma_(V x, V y, V z, M mask, V src) noexcept {
	return select_<ISA, T>(fnma_<ISA, T>(x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
