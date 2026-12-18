#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CAST_H_
#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/vx/hw/cpu/Cast.h>
#if defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/Cast.h>
#endif
#endif
