#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKAND_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKAND_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline M mask_and_(riscv_tag, M x, M y) noexcept {
    return rvv_ret<M>(__riscv_vand_vv_u8m1(rvv_u8(x), rvv_u8(y), rvv_bytes_vl()));
}

template <arch::ISA ISA, arithmetic_type T, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(riscv_tag, M x, M y, ControlMask mask) noexcept {
    constexpr std::size_t vl = rvv_bytes_vl();
    return rvv_ret<M>(__riscv_vand_vv_u8m1(__riscv_vand_vv_u8m1(rvv_u8(x), rvv_u8(y), vl), rvv_u8(mask), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_and_(riscv_tag, M x, M y, ControlMask mask, M src) noexcept {
    return rvv_select_raw<T>(mask_and_<ISA, T>(riscv_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
