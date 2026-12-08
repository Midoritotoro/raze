#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_BITXOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_BITXOR_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V bit_xor_(riscv_tag, V x, V y) noexcept {
    return rvv_ret<V>(__riscv_vxor_vv_u8m1(rvv_u8(x), rvv_u8(y), rvv_bytes_vl()));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V bit_xor_(riscv_tag, V x, V y, M mask) noexcept {
    return rvv_selectz_raw(bit_xor_<ISA, T>(riscv_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V bit_xor_(riscv_tag, V x, V y, M mask, V src) noexcept {
    return rvv_select_raw<T>(bit_xor_<ISA, T>(riscv_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
