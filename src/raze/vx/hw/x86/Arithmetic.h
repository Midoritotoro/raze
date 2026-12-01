#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_ARITHMETIC_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/arithmetic/Abs.h>
#include <src/raze/vx/hw/x86/arithmetic/Add.h>
#include <src/raze/vx/hw/x86/arithmetic/Div.h>
#include <src/raze/vx/hw/x86/arithmetic/Rem.h>
#include <src/raze/vx/hw/x86/arithmetic/Fma.h>
#include <src/raze/vx/hw/x86/arithmetic/Fms.h>
#include <src/raze/vx/hw/x86/arithmetic/Fnma.h>
#include <src/raze/vx/hw/x86/arithmetic/Fnms.h>
#include <src/raze/vx/hw/x86/arithmetic/Mul.h>
#include <src/raze/vx/hw/x86/arithmetic/Negate.h>
#include <src/raze/vx/hw/x86/arithmetic/Sub.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/x86/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/x86/arithmetic/Convert.h>
#include <src/raze/vx/hw/x86/arithmetic/Sqrt.h>
#include <src/raze/vx/hw/x86/arithmetic/Rsqrt.h>
#include <src/raze/vx/hw/x86/arithmetic/Rcp.h>
#include <src/raze/vx/hw/x86/arithmetic/CopySign.h>
#include <src/raze/vx/hw/x86/arithmetic/Nearest.h>
#include <src/raze/vx/hw/x86/arithmetic/Floor.h>
#include <src/raze/vx/hw/x86/arithmetic/Ceil.h>
#include <src/raze/vx/hw/x86/arithmetic/Trunc.h>
#include <src/raze/vx/hw/x86/arithmetic/Round.h>

#else
#  undef __RAZE_HDR_ENTER__
#endif
