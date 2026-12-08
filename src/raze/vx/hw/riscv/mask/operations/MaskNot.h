#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKNOT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline M mask_not_(riscv_tag, M x) noexcept {
    return rvv_ret<M>(__riscv_vnot_v_u8m1(rvv_u8(x), rvv_bytes_vl()));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(riscv_tag, M x, ControlMask mask) noexcept {
    return rvv_selectz_raw(mask_not_<ISA, N, T>(riscv_tag{}, x), mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_not_(riscv_tag, M x, ControlMask mask, M src) noexcept {
    return rvv_select_raw<T>(mask_not_<ISA, N, T>(riscv_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
