#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_LEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_LEFTSHIFT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    constexpr std::size_t vl = rvv_vl<T>();
    if (shift >= bits)
        return rvv_ret<V>(rvv_zero_u8());
    if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vsll_vx_u8m1(rvv_u8(x), shift, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsll_vx_u16m1(rvv_u16(x), shift, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsll_vx_u32m1(rvv_u32(x), shift, vl));
    else                               return rvv_ret<V>(__riscv_vsll_vx_u64m1(rvv_u64(x), shift, vl));
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (static_cast<u64>(Shift) >= bits) {
        return rvv_ret<V>(rvv_zero_u8());
    }
    else {
        return left_shift_<ISA, T>(riscv_tag{}, x, static_cast<u32>(Shift));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, u32 shift, M mask) noexcept {
    return rvv_selectz_raw(left_shift_<ISA, T>(riscv_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, u32 shift, M mask, V src) noexcept {
    return rvv_select_raw<T>(left_shift_<ISA, T>(riscv_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return rvv_selectz_raw(left_shift_<ISA, T>(riscv_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return rvv_select_raw<T>(left_shift_<ISA, T>(riscv_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
