#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_ARITHMETIC_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_ARITHMETIC_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/configurable/arithmetic/Options.h>
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/arithmetic/Sub.h>
#include <src/raze/vx/hw/configurable/arithmetic/Mul.h>
#include <src/raze/vx/hw/configurable/arithmetic/Div.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rem.h>
#include <src/raze/vx/hw/configurable/arithmetic/Negate.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/configurable/arithmetic/Clamp.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>
#include <src/raze/vx/hw/configurable/arithmetic/Sqrt.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rcp.h>
#include <src/raze/vx/hw/configurable/arithmetic/CopySign.h>
#include <src/raze/vx/hw/configurable/arithmetic/Nearest.h>
#include <src/raze/vx/hw/configurable/arithmetic/Floor.h>
#include <src/raze/vx/hw/configurable/arithmetic/Ceil.h>
#include <src/raze/vx/hw/configurable/arithmetic/Trunc.h>
#include <src/raze/vx/hw/configurable/arithmetic/Round.h>


#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/Arithmetic.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN


__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
