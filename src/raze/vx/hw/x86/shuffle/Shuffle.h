#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SHUFFLE_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/shuffle/Reverse.h>
#include <src/raze/vx/hw/x86/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/x86/shuffle/RotateRight.h>
#include <src/raze/vx/hw/x86/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/x86/shuffle/SlideRight.h>
#include <src/raze/vx/hw/x86/shuffle/Splat.h>

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern> 
raze_always_inline pattern_vector_t<Pattern> shuffle_(x86_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
	if constexpr (is_reverse(p)) {
		return reverse_(x86_tag{}, x, p);
	}
	else if constexpr (is_splat(p)) {
		if constexpr (p.template at<0>() == shuffle_zero) return zero<pattern_vector_t<Pattern>>();
		return splat_(x86_tag{}, x, p);
	}
	else {
		return generic_shuffle_(x86_tag{}, x, p);
	}
}

template <simd_type V, index_simd_type Index>
raze_always_inline V shuffle_(x86_tag, const V& x, const Index& idx) noexcept
	requires (index_type_for<Index, V>)
{
	return generic_shuffle_(x86_tag{}, x, idx);
}

__RAZE_VX_NAMESPACE_END
#endif // defined(raze_processor_x86)
#endif
