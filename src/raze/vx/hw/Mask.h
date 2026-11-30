#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_MASK_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_MASK_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_MASK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/configurable/mask/AllOf.h>
#include <src/raze/vx/hw/configurable/mask/AnyOf.h>
#include <src/raze/vx/hw/configurable/mask/NoneOf.h>
#include <src/raze/vx/hw/configurable/mask/IsContiguous.h>
#include <src/raze/vx/hw/configurable/mask/CountSet.h>
#include <src/raze/vx/hw/configurable/mask/FindFirstSet.h>
#include <src/raze/vx/hw/configurable/mask/FindNextSet.h>
#include <src/raze/vx/hw/configurable/mask/FindFirstNotSet.h>
#include <src/raze/vx/hw/configurable/mask/FindLastSet.h>
#include <src/raze/vx/hw/configurable/mask/FindLastNotSet.h>
#include <src/raze/vx/hw/configurable/mask/ClearFirst.h>
#include <src/raze/vx/hw/configurable/mask/ClearLast.h>
#include <src/raze/vx/hw/configurable/mask/FirstN.h>

#else
#  undef __RAZE_HDR_ENTER__
#endif
