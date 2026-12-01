#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHAPE_CONCAT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/Cast.h>
#include <src/raze/vx/hw/x86/shuffle/SlideLeft.h>
#include <src/raze/vx/storage/VectorStorage.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, class V>
concept can_concatenate_into_native_register = (vector_default_size<ISA> / 8) >= (sizeof(V) * 2);

template <arch::ISA ISA, intrin_type V>
raze_always_inline auto concat_(V x, V y) noexcept {
	if constexpr (can_concatenate_into_native_register<ISA, V>) {
		if constexpr (sizeof(V) == 16 && has_avx<ISA>) return _mm256_insertf128_si256(as<__m256i>(x), as<__m128i>(y), 1);
		else if constexpr (sizeof(V) == 32 && has_avx512f<ISA>) return _mm512_inserti64x4(as<__m512i>(x), as<__m256i>(y), 1);
	}
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
