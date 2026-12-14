#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_BITNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_BITNOT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x, std::size_t vl) noexcept {
    if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vnot_v_u8m1(rvv_u8(x), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vnot_v_u16m1(rvv_u16(x), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vnot_v_u32m1(rvv_u32(x), vl));
    else                               return rvv_ret<V>(__riscv_vnot_v_u64m1(rvv_u64(x), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x) noexcept {
    return bit_not_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_selectz_raw<T>(bit_not_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl)), mask, vl);
    else
        return rvv_selectz_raw<T>(bit_not_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return bit_not_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return bit_not_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vnot_v_u8m1_tu(rvv_u8(src), rvv_u8(x), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vnot_v_u16m1_tu(rvv_u16(src), rvv_u16(x), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vnot_v_u32m1_tu(rvv_u32(src), rvv_u32(x), mvl));
        else                               return rvv_ret<V>(__riscv_vnot_v_u64m1_tu(rvv_u64(src), rvv_u64(x), mvl));
    }
    else {
        return rvv_select_raw<T>(bit_not_<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return bit_not_<ISA, T>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return bit_not_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
