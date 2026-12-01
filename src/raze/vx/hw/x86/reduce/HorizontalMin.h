#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_HORIZONTALMIN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/x86/reduce/Fold.h>
#include <src/raze/vx/hw/x86/merge/Select.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline T horizontal_min_(V x) noexcept {
	return mirror_fold_<ISA, T>(x, [] (auto a, auto b) raze_always_inline_lambda { return vertical_min_<ISA, T>(a, b); });
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline T horizontal_min_(V x, M mask) noexcept {
	return mirror_fold_<ISA, T>(select_<ISA, T>(x, mask), [] (auto a, auto b) raze_always_inline_lambda { return vertical_min_<ISA, T>(a, b); });
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline T horizontal_min_(V x, M mask, V src) noexcept {
	return mirror_fold_<ISA, T>(select_<ISA, T>(x, src, mask), [] (auto a, auto b) raze_always_inline_lambda { return vertical_min_<ISA, T>(a, b); });
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
