#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_RIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_BITWISE_RIGHTSHIFT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift, std::size_t vl) noexcept {
    constexpr u32 bits = sizeof(T) * 8;

    if constexpr (std::is_signed_v<T>) {
        const u32 s = (shift >= bits) ? (bits - 1) : shift;

        if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsra_vx_i8m1(rvv_s8(x), s, vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsra_vx_i16m1(rvv_s16(x), s, vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsra_vx_i32m1(rvv_s32(x), s, vl));
        else return rvv_ret<V>(__riscv_vsra_vx_i64m1(rvv_s64(x), s, vl));
    }
    else {
        if (shift >= bits) return rvv_zero<V, T>(vl);

        if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsrl_vx_u8m1(rvv_u8(x), shift, vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsrl_vx_u16m1(rvv_u16(x), shift, vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsrl_vx_u32m1(rvv_u32(x), shift, vl));
        else return rvv_ret<V>(__riscv_vsrl_vx_u64m1(rvv_u64(x), shift, vl));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift) noexcept {
    return right_shift_<ISA, T>(riscv_tag{}, x, shift, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift>, std::size_t vl) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) return x;
    else if constexpr (!std::is_signed_v<T> && static_cast<u64>(Shift) >= bits) return rvv_zero<V, T>(vl);
    else {
        constexpr u32 s = (static_cast<u64>(Shift) >= bits) ? (bits - 1) : static_cast<u32>(Shift);
        return right_shift_<ISA, T>(riscv_tag{}, x, s, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift) noexcept {
    return right_shift_<ISA, T>(riscv_tag{}, x, shift, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return right_shift_<ISA, T>(riscv_tag{}, x, shift, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return right_shift_<ISA, T>(riscv_tag{}, x, shift, static_cast<std::size_t>(mask.vl));
    else
        return right_shift_<ISA, T>(riscv_tag{}, x, shift, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, u32 shift, M mask, V src) noexcept {
    return right_shift_<ISA, T>(riscv_tag{}, x, shift, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_selectz_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, static_cast<std::size_t>(mask.vl)), mask, vl);
    else
        return rvv_selectz_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return right_shift_<ISA, T>(riscv_tag{}, x, shift, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(right_shift_<ISA, T>(riscv_tag{}, x, shift, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(riscv_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return right_shift_<ISA, T>(riscv_tag{}, x, shift, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
