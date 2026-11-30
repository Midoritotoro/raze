#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_SHUFFLE_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_SHUFFLE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>

#include <src/raze/vx/hw/configurable/shuffle/Shuffle.h>
#include <src/raze/vx/hw/configurable/shuffle/Reverse.h>
#include <src/raze/vx/hw/configurable/shuffle/Splat.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideRight.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideLeftMerge.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideRightMerge.h>
#include <src/raze/vx/hw/configurable/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/configurable/shuffle/RotateRight.h>
#include <src/raze/vx/hw/configurable/shuffle/SwapAdjacent.h>


#else
#  undef __RAZE_HDR_ENTER__
#endif
