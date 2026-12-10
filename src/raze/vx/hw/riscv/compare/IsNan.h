#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNAN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNAN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline rvv_mask_vec_t<T> is_nan_(riscv_tag, V x) noexcept {
    using R = rvv_mask_vec_t<T>;
    constexpr std::size_t vl = rvv_vl<T>();

    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t fx = rvv_f32(x);
        return rvv_from_pred<R, T>(__riscv_vmfne_vv_f32m1_b32(fx, fx, vl));
    }
    else {
        const vfloat64m1_t dx = rvv_f64(x);
        return rvv_from_pred<R, T>(__riscv_vmfne_vv_f64m1_b64(dx, dx, vl));
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline auto is_nan_(riscv_tag, V x, M mask) noexcept {
    return rvv_mask_and(is_nan_<ISA, T>(riscv_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
