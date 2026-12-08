#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y) noexcept {
    constexpr std::size_t vl = rvv_bytes_vl();
    return rvv_ret<V>(__riscv_vand_vv_u8m1(__riscv_vnot_v_u8m1(rvv_u8(x), vl), rvv_u8(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask) noexcept {
    return rvv_selectz_raw(bit_andnot_<ISA, T>(riscv_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask, V src) noexcept {
    return rvv_select_raw<T>(bit_andnot_<ISA, T>(riscv_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
