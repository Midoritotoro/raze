#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MERGE_SELECT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, V src, M mask) noexcept {
    return rvv_select_raw<T>(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, M mask) noexcept {
    return rvv_selectz_raw(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
