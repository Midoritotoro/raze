#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_PREFETCH_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <i32 Hint>
raze_always_inline void prefetch_(armneon_tag, const void* addr) noexcept {
#if defined(raze_cpp_msvc)
    __prefetch(addr);
#else
    __builtin_prefetch(addr, 0, Hint < 0 ? 0 : (Hint > 3 ? 3 : Hint));
#endif
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_PREFETCH_H_
