#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_BITWISE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_BITWISE_H_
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


#include <src/raze/vx/hw/cpu/Bitwise.h>
#include <src/raze/vx/hw/arm/neon/Bitwise.h>
#include <src/raze/vx/hw/arm/sve/Bitwise.h>
#include <src/raze/vx/hw/ppc/Bitwise.h>
#include <src/raze/vx/hw/riscv/Bitwise.h>
#include <src/raze/vx/hw/wasm/Bitwise.h>
#include <src/raze/vx/hw/x86/Bitwise.h>

__RAZE_VX_NAMESPACE_BEGIN


__RAZE_VX_NAMESPACE_END
#endif
