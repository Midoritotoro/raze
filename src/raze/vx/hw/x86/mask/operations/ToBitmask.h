#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_TOBITMASK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/mask/operations/ToMask.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA	ISA, arithmetic_type T, intrin_type V>
raze_always_inline auto to_bitmask_(V x) noexcept {
	if constexpr (!has_avx512bw<ISA> && sizeof(T) == 2) return to_mask_<ISA, i8>(x);
	else return to_mask_<ISA, T>(x);
}

template <arch::ISA	ISA, arithmetic_type T, std::unsigned_integral M>
raze_always_inline auto to_bitmask_(M x) noexcept {
	return x;
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
