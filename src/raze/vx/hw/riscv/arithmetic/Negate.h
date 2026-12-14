#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_NEGATE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_NEGATE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfneg_v_f32m1(rvv_f32(x), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfneg_v_f64m1(rvv_f64(x), vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vneg_v_i8m1(rvv_s8(x), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vneg_v_i16m1(rvv_s16(x), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vneg_v_i32m1(rvv_s32(x), vl));
    else return rvv_ret<V>(__riscv_vneg_v_i64m1(rvv_s64(x), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x) noexcept {
    return negate_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return negate_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(negate_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return negate_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return negate_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfneg_v_f32m1_tu(rvv_f32(src), rvv_f32(x), mvl));
        else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfneg_v_f64m1_tu(rvv_f64(src), rvv_f64(x), mvl));
        else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vneg_v_i8m1_tu(rvv_s8(src), rvv_s8(x), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vneg_v_i16m1_tu(rvv_s16(src), rvv_s16(x), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vneg_v_i32m1_tu(rvv_s32(src), rvv_s32(x), mvl));
        else return rvv_ret<V>(__riscv_vneg_v_i64m1_tu(rvv_s64(src), rvv_s64(x), mvl));
    }
    else {
        return rvv_select_raw<T>(negate_<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V negate_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return negate_<ISA, T>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return negate_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
