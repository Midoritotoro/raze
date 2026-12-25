#ifndef RAZE_GUARD_SRC_RAZE_MATH_MATHBACKENDINCLUDES_H_
#define RAZE_GUARD_SRC_RAZE_MATH_MATHBACKENDINCLUDES_H_
#include <src/raze/math/MathDispatch.h>
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Math.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/math/Math.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/math/Math.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/math/Math.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/math/Math.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/math/Math.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/math/Trig.h>
#  include <src/raze/vx/hw/x86/math/InvTrig.h>
#  include <src/raze/vx/hw/x86/math/Exp.h>
#  include <src/raze/vx/hw/x86/math/Log.h>
#  include <src/raze/vx/hw/x86/math/Hyperbolic.h>
#  include <src/raze/vx/hw/x86/math/Power.h>
#  include <src/raze/vx/hw/x86/math/Special.h>
#  include <src/raze/vx/hw/x86/math/FpManip.h>
#endif
#endif
