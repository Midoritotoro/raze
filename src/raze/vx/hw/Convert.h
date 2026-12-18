#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONVERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONVERT_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/Config.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/Convert.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/Convert.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/Convert.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/Convert.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/Convert.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/Convert.h>
#endif
#endif
