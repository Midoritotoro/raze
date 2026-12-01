#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_SHUFFLE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_SHUFFLE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_SHUFFLE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_SHUFFLE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_SHUFFLE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_SHUFFLE_H_ 1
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
