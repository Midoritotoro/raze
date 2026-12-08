#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_PREFETCH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_PREFETCH_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <i32 Hint>
raze_always_inline void prefetch_(riscv_tag, const void* addr) noexcept {
    __builtin_prefetch(addr, 0, Hint < 0 ? 0 : (Hint > 3 ? 3 : Hint));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
