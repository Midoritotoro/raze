#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_CONSTRUCT_ALLBITS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/traits/SimdTypeCheck.h>
#include <src/raze/vx/hw/x86/compare/Equal.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/mask/operations/ToVector.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_always_inline V all_bits_() noexcept {
	if constexpr (has_avx512f<ISA> && sizeof(V) >= 64) {
		auto z = _mm512_undefined_epi32();
		return as<V>(_mm512_ternarylogic_epi32(z, z, z, 0xff));
	}
	else if constexpr (has_avx512vl<ISA> && sizeof(V) >= 16) {
		if constexpr (sizeof(V) == 32) {
			auto z = _mm256_undefined_si256();
			return as<V>(_mm256_ternarylogic_epi32(z, z, z, 0xff));
		}
		else {
			auto z = _mm_undefined_si128();
			return as<V>(_mm_ternarylogic_epi32(z, z, z, 0xff));
		}
	}
	else if constexpr (has_avx<ISA> && !has_avx2<ISA> && sizeof(V) >= 16) {
		using FV = traits::deduce_simd_vector_type<f32, raze_sizeof_in_bits(V)>;
		return as<V>(equal_<ISA, f32>(zero_<ISA, FV, f32>(), zero_<ISA, FV, f32>()));
	}
	else if constexpr (sizeof(V) >= 16) {
		using IV = traits::deduce_simd_vector_type<i32, raze_sizeof_in_bits(V)>;
		return as<V>(equal_<ISA, i32>(zero_<ISA, IV, i32>(), zero_<ISA, IV, i32>()));
	}
	else {
		using IT = typename IntegerForSizeof<V>::Signed;
		return math::bit_cast<V>(IT(~IT(0)));
	}
}

template <arch::ISA	ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type Mask>
raze_always_inline V all_bits_(Mask mask) noexcept {
	if constexpr (!std::same_as<std::remove_cvref_t<Mask>, bool>) return to_vector_<ISA, V, T>(mask);
	else return select_<ISA, T>(all_bits_<ISA, V, T>(), mask);

}

template <arch::ISA	ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type Mask>
raze_always_inline V all_bits_(Mask mask, V src) noexcept {
	return select_<ISA, T>(all_bits_<ISA, V, T>(), src, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
