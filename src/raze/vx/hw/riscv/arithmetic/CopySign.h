#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsgnj_vv_f32m1(rvv_f32(mag), rvv_f32(sgn), vl));
    else return rvv_ret<V>(__riscv_vfsgnj_vv_f64m1(rvv_f64(mag), rvv_f64(sgn), vl));
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn) noexcept {
    return copysign_<ISA, T>(riscv_tag{}, mag, sgn, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return copysign_<ISA, T>(riscv_tag{}, mag, sgn, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(copysign_<ISA, T>(riscv_tag{}, mag, sgn, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return copysign_<ISA, T>(riscv_tag{}, mag, sgn, static_cast<std::size_t>(mask.vl));
    else
        return copysign_<ISA, T>(riscv_tag{}, mag, sgn, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsgnj_vv_f32m1_tu(rvv_f32(src), rvv_f32(mag), rvv_f32(sgn), mvl));
        else return rvv_ret<V>(__riscv_vfsgnj_vv_f64m1_tu(rvv_f64(src), rvv_f64(mag), rvv_f64(sgn), mvl));
    }
    else {
        return rvv_select_raw<T>(copysign_<ISA, T>(riscv_tag{}, mag, sgn, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return copysign_<ISA, T>(riscv_tag{}, mag, sgn, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return copysign_<ISA, T>(riscv_tag{}, mag, sgn, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
