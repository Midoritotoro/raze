#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CEIL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_CEIL_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T, unsigned int Rm, rvv_intrin_type V>
raze_nodiscard raze_always_inline V rvv_round_rm(V x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();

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

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x) noexcept {
    return rvv_round_rm<T, __RISCV_FRM_RUP>(x);
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask) noexcept {
    return rvv_selectz_raw(ceil_<ISA, T>(riscv_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V ceil_(riscv_tag, V x, M mask, V src) noexcept {
    return rvv_select_raw<T>(ceil_<ISA, T>(riscv_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
