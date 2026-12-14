#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CEIL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CEIL_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T, unsigned int Rm, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V rvv_round_rm(V x, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto fx = rvv_f32(x);
        return rvv_ret<V>(__riscv_vmerge_vvm_f32m1(fx, __riscv_vfsgnj_vv_f32m1(__riscv_vfcvt_f_x_v_f32m1(
            __riscv_vfcvt_x_f_v_i32m1_rm(fx, Rm, vl), vl), fx, vl), __riscv_vmflt_vf_f32m1_b32(
                __riscv_vfabs_v_f32m1(fx, vl), 8388608.0f, vl), vl));
    }
    else {
        const auto dx = rvv_f64(x);
        return rvv_ret<V>(__riscv_vmerge_vvm_f64m1(dx, __riscv_vfsgnj_vv_f64m1(__riscv_vfcvt_f_x_v_f64m1(
            __riscv_vfcvt_x_f_v_i64m1_rm(dx, Rm, vl), vl), dx, vl), __riscv_vmflt_vf_f64m1_b64(
                __riscv_vfabs_v_f64m1(dx, vl), 4503599627370496.0, vl), vl));
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, std::size_t vl) noexcept {
    return rvv_round_rm<T, __RISCV_FRM_RUP>(x, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x) noexcept {
    return ceil_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return ceil_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(ceil_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return ceil_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return ceil_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(ceil_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl)), src, mask, static_cast<std::size_t>(mask.vl));
    else
        return rvv_select_raw<T>(ceil_<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return ceil_<ISA, T>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return ceil_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
