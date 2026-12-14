#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_ANDNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_ANDNOT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vand_vv_u8m1(__riscv_vnot_v_u8m1(rvv_u8(x), vl), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vand_vv_u16m1(__riscv_vnot_v_u16m1(rvv_u16(x), vl), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vand_vv_u32m1(__riscv_vnot_v_u32m1(rvv_u32(x), vl), rvv_u32(y), vl));
    else                               return rvv_ret<V>(__riscv_vand_vv_u64m1(__riscv_vnot_v_u64m1(rvv_u64(x), vl), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y) noexcept {
    return bit_andnot_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_selectz_raw<T>(bit_andnot_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl)), mask, vl);
    else
        return rvv_selectz_raw<T>(bit_andnot_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return bit_andnot_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return bit_andnot_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vand_vv_u8m1_tu(rvv_u8(src), __riscv_vnot_v_u8m1(rvv_u8(x), mvl), rvv_u8(y), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vand_vv_u16m1_tu(rvv_u16(src), __riscv_vnot_v_u16m1(rvv_u16(x), mvl), rvv_u16(y), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vand_vv_u32m1_tu(rvv_u32(src), __riscv_vnot_v_u32m1(rvv_u32(x), mvl), rvv_u32(y), mvl));
        else                               return rvv_ret<V>(__riscv_vand_vv_u64m1_tu(rvv_u64(src), __riscv_vnot_v_u64m1(rvv_u64(x), mvl), rvv_u64(y), mvl));
    }
    else {
        return rvv_select_raw<T>(bit_andnot_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_andnot_(riscv_tag, V x, V y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return bit_andnot_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return bit_andnot_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
