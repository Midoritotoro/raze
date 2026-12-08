#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARITHMETIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARITHMETIC_H_
#include <src/raze/vx/hw/configurable/arithmetic/Add.h>
#include <src/raze/vx/hw/configurable/arithmetic/Sub.h>
#include <src/raze/vx/hw/configurable/arithmetic/Mul.h>
#include <src/raze/vx/hw/configurable/arithmetic/Div.h>
#include <src/raze/vx/hw/configurable/arithmetic/Rem.h>
#include <src/raze/vx/hw/configurable/arithmetic/Negate.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMax.h>
#include <src/raze/vx/hw/configurable/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/configurable/arithmetic/Convert.h>


#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/arm/neon/Arithmetic.h>
#include <src/raze/vx/hw/arm/sve/Arithmetic.h>
#include <src/raze/vx/hw/ppc/Arithmetic.h>
#include <src/raze/vx/hw/riscv/Arithmetic.h>
#include <src/raze/vx/hw/wasm/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Convert.h>
#include <src/raze/vx/hw/x86/Arithmetic.h>

__RAZE_VX_NAMESPACE_BEGIN


__RAZE_VX_NAMESPACE_END
#endif
