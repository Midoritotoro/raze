#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_ZERO_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Construct.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_intrin_type V>
raze_nodiscard raze_always_inline V zero_(riscv_tag) noexcept {
    return rvv_ret<V>(rvv_zero_u8());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
