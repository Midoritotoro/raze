#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ADD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V add_(riscv_tag, V x, V y) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>)      return rvv_ret<V>(__riscv_vfadd_vv_f32m1(rvv_f32(x), rvv_f32(y), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfadd_vv_f64m1(rvv_f64(x), rvv_f64(y), vl));
    else if constexpr (sizeof(T) == 1)         return rvv_ret<V>(__riscv_vadd_vv_u8m1(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2)         return rvv_ret<V>(__riscv_vadd_vv_u16m1(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4)         return rvv_ret<V>(__riscv_vadd_vv_u32m1(rvv_u32(x), rvv_u32(y), vl));
    else                                       return rvv_ret<V>(__riscv_vadd_vv_u64m1(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V add_(riscv_tag, V x, V y, M mask) noexcept {
    return rvv_selectz_raw(add_<ISA, T>(riscv_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V add_(riscv_tag, V x, V y, M mask, V src) noexcept {
    return rvv_select_raw<T>(add_<ISA, T>(riscv_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
