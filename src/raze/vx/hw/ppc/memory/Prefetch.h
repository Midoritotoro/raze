#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MEMORY_PREFETCH_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <i32 Hint>
raze_always_inline void prefetch_(ppc_tag, const void* addr) noexcept {
    __builtin_prefetch(addr, 0, Hint < 0 ? 0 : (Hint > 3 ? 3 : Hint));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

