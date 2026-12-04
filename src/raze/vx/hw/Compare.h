#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_COMPARE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_COMPARE_H_
#include <src/raze/compatibility/Compatibility.h>

#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/configurable/compare/IsLess.h>
#  include <src/raze/vx/hw/configurable/compare/IsLessEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsGreater.h>
#  include <src/raze/vx/hw/configurable/compare/IsGreaterEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsEqual.h>
#  include <src/raze/vx/hw/configurable/compare/IsNotEqual.h>
#endif
#endif
