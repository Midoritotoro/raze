#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/shuffle/Reverse.h>
#include <src/raze/vx/hw/x86/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/x86/shuffle/RotateRight.h>
#include <src/raze/vx/hw/x86/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/x86/shuffle/SlideRight.h>
#include <src/raze/vx/hw/x86/shuffle/Splat.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern> 
raze_always_inline pattern_vector_t<Pattern> shuffle_(const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
	if constexpr (is_reverse(p)) {
		return reverse_(x, p);
	}
	else if constexpr (is_splat(p)) {
		return splat_(x, p);
	}
	else {
		return generic_shuffle_(x, p);
	}
}

template <simd_type V, index_simd_type Index>
raze_always_inline V shuffle_(const V& x, const Index& idx) noexcept
	requires (index_type_for<Index, V>)
{
	return generic_shuffle_(x, idx);
}

__RAZE_VX_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
