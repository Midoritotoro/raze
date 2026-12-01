#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMAX_H_
#include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/x86/reduce/Fold.h>


__RAZE_VX_NAMESPACE_BEGIN 

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline T horizontal_max_(V x) noexcept {
	return mirror_fold_<ISA, T>(x, [] (auto a, auto b) raze_always_inline_lambda { 
		return vertical_max_<ISA, T>(a, b);
	});
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline T horizontal_max_(V x, M mask) noexcept {
	return mirror_fold_<ISA, T>(select_<ISA, T>(x, mask), [] (auto a, auto b) raze_always_inline_lambda { 
		return vertical_max_<ISA, T>(a, b);
	});
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline T horizontal_max_(V x, M mask, V src) noexcept {
	return mirror_fold_<ISA, T>(select_<ISA, T>(x, src, mask), [] (auto a, auto b) raze_always_inline_lambda { 
		return vertical_max_<ISA, T>(a, b);
	});
}

__RAZE_VX_NAMESPACE_END
#endif
