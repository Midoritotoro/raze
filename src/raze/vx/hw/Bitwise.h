#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_BITWISE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_BITWISE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_BITWISE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/configurable/bitwise/And.h>
#include <src/raze/vx/hw/configurable/bitwise/AndNot.h>
#include <src/raze/vx/hw/configurable/bitwise/NotAnd.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/bitwise/Xor.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftLeft.h>
#include <src/raze/vx/hw/configurable/bitwise/ShiftRight.h>
#include <src/raze/vx/hw/configurable/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/configurable/bitwise/AsTernaryMask.h>


#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/Bitwise.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN


__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
