#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_SIGNBIT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_SIGNBIT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline rvv_mask_vec_t<T> signbit_(riscv_tag, V x) noexcept {
    using R = rvv_mask_vec_t<T>;
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>)
        return rvv_from_pred<R, T>(__riscv_vmslt_vx_i32m1_b32(rvv_s32(x), 0, vl));
    else
        return rvv_from_pred<R, T>(__riscv_vmslt_vx_i64m1_b64(rvv_s64(x), 0, vl));
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline auto signbit_(riscv_tag, V x, M mask) noexcept {
    return rvv_mask_and(signbit_<ISA, T>(riscv_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
