#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_ANYOF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/mask/operations/NoneOf.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M>
raze_always_inline bool any_of_(M x) noexcept {
	return !none_of_<ISA, T>(x);
}

template <arch::ISA ISA, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask>
raze_always_inline bool any_of_(M x, ControlMask mask) noexcept
	requires((intrin_type<M>&& intrin_type<ControlMask>) || (std::unsigned_integral<M> && std::unsigned_integral<ControlMask>))
{
	return !none_of_<ISA, T>(x, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
