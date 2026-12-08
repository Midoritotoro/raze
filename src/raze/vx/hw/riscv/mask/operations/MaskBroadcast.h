#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(riscv_tag) noexcept {
    return rvv_ret<M>(rvv_zero_u8());
}

template <arch::ISA ISA, u32 N, rvv_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(riscv_tag, bool v) noexcept {
    return rvv_ret<M>(__riscv_vmv_v_x_u8m1(v ? 0xFFu : 0x00u, rvv_bytes_vl()));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
