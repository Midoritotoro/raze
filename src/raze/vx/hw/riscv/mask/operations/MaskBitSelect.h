#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBITSELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBITSELECT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline M mask_bitselect_(riscv_tag, M x, M src, M mask) noexcept {
    return rvv_select_raw<T>(x, src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
