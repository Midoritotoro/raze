#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_PREFETCH_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/Prefetch.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <i32 Hint>
raze_always_inline void prefetch_(armsve_tag, const void* addr) noexcept {
    __builtin_prefetch(addr, 0, Hint < 0 ? 0 : (Hint > 3 ? 3 : Hint));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_PREFETCH_H_
