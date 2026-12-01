#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_COMPARE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_COMPARE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_COMPARE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_COMPARE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_COMPARE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_COMPARE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_COMPARE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_COMPARE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_COMPARE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_COMPARE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_COMPARE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_COMPARE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/configurable/compare/IsLess.h>
#  include <src/raze/vx/hw/configurable/compare/IsLessEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsGreater.h>
#  include <src/raze/vx/hw/configurable/compare/IsGreaterEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsNotEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsNan.h>
#  include <src/raze/vx/hw/configurable/compare/IsInf.h>
#  include <src/raze/vx/hw/configurable/compare/IsFinite.h>
#  include <src/raze/vx/hw/configurable/compare/IsNotFinite.h>
#  include <src/raze/vx/hw/configurable/compare/IsNormal.h>
#  include <src/raze/vx/hw/configurable/compare/IsSubnormal.h>
#  include <src/raze/vx/hw/configurable/compare/IsZero.h>
#  include <src/raze/vx/hw/configurable/compare/SignBit.h>
#  include <src/raze/vx/hw/configurable/compare/IsUnordered.h>
#endif

#else
#  undef __RAZE_HDR_ENTER__
#endif
