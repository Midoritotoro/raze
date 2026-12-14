#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_SIGNBIT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_SIGNBIT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> signbit_(riscv_tag, V x, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmslt_vx_i32m1_b32(rvv_s32(x), 0, vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmslt_vx_i64m1_b64(rvv_s64(x), 0, vl), vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> signbit_(riscv_tag, V x) noexcept {
    return signbit_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> signbit_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return signbit_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(signbit_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> signbit_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return signbit_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return signbit_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
