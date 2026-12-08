#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNOTFINITE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISNOTFINITE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline rvv_mask_vec_t<T> is_not_finite_(riscv_tag, V x) noexcept {
    using R = rvv_mask_vec_t<T>;
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        const vuint32m1_t cls = __riscv_vfclass_v_u32m1(rvv_f32(x), vl);
        return rvv_from_pred<R, T>(__riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(cls, 0x381u, vl), 0u, vl));
    }
    else {
        const vuint64m1_t cls = __riscv_vfclass_v_u64m1(rvv_f64(x), vl);
        return rvv_from_pred<R, T>(__riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(cls, 0x381ull, vl), 0ull, vl));
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline auto is_not_finite_(riscv_tag, V x, M mask) noexcept {
    return rvv_mask_and(is_not_finite_<ISA, T>(riscv_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
