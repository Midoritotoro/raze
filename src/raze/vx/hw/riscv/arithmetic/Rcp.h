#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_RCP_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_RCP_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_intrin_type V>
raze_nodiscard raze_always_inline V rcp_(riscv_tag, V x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t fx = rvv_f32(x);
        if constexpr (Raw) {
            const vfloat32m1_t e = __riscv_vfrec7_v_f32m1(fx, vl);
            const vfloat32m1_t two = __riscv_vfmv_v_f_f32m1(2.0f, vl);
            const vfloat32m1_t refined = __riscv_vfmul_vv_f32m1(e, __riscv_vfnmsac_vv_f32m1(two, fx, e, vl), vl);
            const vuint32m1_t cls = __riscv_vfclass_v_u32m1(fx, vl);
            const vbool32_t special = __riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(cls, 0x399u, vl), 0u, vl);
            return rvv_ret<V>(__riscv_vmerge_vvm_f32m1(refined, e, special, vl));
        }
        else {
            return rvv_ret<V>(__riscv_vfrdiv_vf_f32m1(fx, 1.0f, vl));
        }
    }
    else {
        const vfloat64m1_t dx = rvv_f64(x);
        if constexpr (Raw) {
            const vfloat64m1_t e = __riscv_vfrec7_v_f64m1(dx, vl);
            const vfloat64m1_t two = __riscv_vfmv_v_f_f64m1(2.0, vl);
            const vfloat64m1_t refined = __riscv_vfmul_vv_f64m1(e, __riscv_vfnmsac_vv_f64m1(two, dx, e, vl), vl);
            const vuint64m1_t cls = __riscv_vfclass_v_u64m1(dx, vl);
            const vbool64_t special = __riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(cls, 0x399u, vl), 0u, vl);
            return rvv_ret<V>(__riscv_vmerge_vvm_f64m1(refined, e, special, vl));
        }
        else {
            return rvv_ret<V>(__riscv_vfrdiv_vf_f64m1(dx, 1.0, vl));
        }
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V rcp_(riscv_tag, V x, M mask) noexcept {
    return rvv_selectz_raw(rcp_<ISA, T, Raw>(riscv_tag{}, x), mask);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V rcp_(riscv_tag, V x, M mask, V src) noexcept {
    return rvv_select_raw<T>(rcp_<ISA, T, Raw>(riscv_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
