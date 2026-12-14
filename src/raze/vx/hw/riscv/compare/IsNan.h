#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNAN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNAN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_nan_(riscv_tag, V x, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t fx = rvv_f32(x);
        return rvv_from_pred<R, T>(__riscv_vmfne_vv_f32m1_b32(fx, fx, vl), vl);
    }
    else {
        const vfloat64m1_t dx = rvv_f64(x);
        return rvv_from_pred<R, T>(__riscv_vmfne_vv_f64m1_b64(dx, dx, vl), vl);
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_nan_(riscv_tag, V x) noexcept {
    return is_nan_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_nan_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_nan_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(is_nan_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_nan_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_nan_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return is_nan_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
