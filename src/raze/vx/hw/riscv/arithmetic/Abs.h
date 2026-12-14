#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfabs_v_f32m1(rvv_f32(x), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfabs_v_f64m1(rvv_f64(x), vl));
    else if constexpr (std::is_unsigned_v<T>) return x;
    else if constexpr (sizeof(T) == 1) {
        const auto sx = rvv_s8(x);
        return rvv_ret<V>(__riscv_vmax_vv_i8m1(sx, __riscv_vneg_v_i8m1(sx, vl), vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto sx = rvv_s16(x);
        return rvv_ret<V>(__riscv_vmax_vv_i16m1(sx, __riscv_vneg_v_i16m1(sx, vl), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto sx = rvv_s32(x);
        return rvv_ret<V>(__riscv_vmax_vv_i32m1(sx, __riscv_vneg_v_i32m1(sx, vl), vl));
    }
    else {
        const auto sx = rvv_s64(x);
        return rvv_ret<V>(__riscv_vmax_vv_i64m1(sx, __riscv_vneg_v_i64m1(sx, vl), vl));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x) noexcept {
    return abs_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return abs_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(abs_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return abs_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return abs_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (std::is_same_v<T, f32>)      return rvv_ret<V>(__riscv_vfabs_v_f32m1_tu(rvv_f32(src), rvv_f32(x), mvl));
        else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfabs_v_f64m1_tu(rvv_f64(src), rvv_f64(x), mvl));
        else return rvv_select_raw<T>(abs_<ISA, T>(riscv_tag{}, x, mvl), src, mask, mvl);
    }
    else {
        return rvv_select_raw<T>(abs_<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return abs_<ISA, T>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return abs_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
