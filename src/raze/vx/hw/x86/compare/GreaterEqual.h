#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_COMPARE_GREATEREQUAL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/compare/LessEqual.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_always_inline auto greater_equal_(V x, V y) noexcept {
	return less_equal_<ISA, T>(y, x);
}

template <arch::ISA	ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type Mask>
raze_always_inline auto greater_equal_(V x, V y, Mask mask) noexcept {
	return less_equal_<ISA, T>(y, x, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
