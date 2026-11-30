#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKBROADCAST_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/construct/Broadcast.h>
#include <src/raze/vx/hw/x86/construct/Zero.h>
#include <src/raze/vx/hw/x86/mask/operations/FirstN.h>


__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, raw_mask_type M, arithmetic_type T>
raze_always_inline M mask_broadcast_(bool v) noexcept {
	if constexpr (intrin_type<M>) return v ? broadcast_<ISA, M>(-1) : zero_<ISA, M, T>();
	else if constexpr (std::is_same_v<M, bool>) return v;
	else return first_n_<ISA, N, M, T>(N * i32(v));
}

template <arch::ISA ISA, raw_mask_type M>
raze_always_inline M mask_zero_() noexcept {
	if constexpr (intrin_type<M>) return zero_<ISA, M, i32>();
	else return 0;
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
