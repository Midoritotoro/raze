#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_RSQRT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_RSQRT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const auto fx = rvv_f32(x);

        if constexpr (Raw) {
            const auto e = __riscv_vfrsqrt7_v_f32m1(fx, vl);
            const auto refined = __riscv_vfmul_vv_f32m1(e, __riscv_vfnmsac_vv_f32m1(__riscv_vfmv_v_f_f32m1(1.5f, vl),
                __riscv_vfmul_vf_f32m1(fx, 0.5f, vl), __riscv_vfmul_vv_f32m1(e, e, vl), vl), vl);
            return rvv_ret<V>(__riscv_vmerge_vvm_f32m1(refined, e, __riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(
                __riscv_vfclass_v_u32m1(fx, vl), 0x39Fu, vl), 0u, vl), vl));
        }
        else return rvv_ret<V>(__riscv_vfrdiv_vf_f32m1(__riscv_vfsqrt_v_f32m1(fx, vl), 1.0f, vl));
    }
    else {
        const auto dx = rvv_f64(x);

        if constexpr (Raw) {
            const auto e = __riscv_vfrsqrt7_v_f64m1(dx, vl);
            return rvv_ret<V>(__riscv_vmerge_vvm_f64m1(__riscv_vfmul_vv_f64m1(e, __riscv_vfnmsac_vv_f64m1(
                __riscv_vfmv_v_f_f64m1(1.5, vl), __riscv_vfmul_vf_f64m1(dx, 0.5, vl), 
                __riscv_vfmul_vv_f64m1(e, e, vl), vl), vl), e, __riscv_vmsne_vx_u64m1_b64(
                    __riscv_vand_vx_u64m1(__riscv_vfclass_v_u64m1(dx, vl), 0x39Fu, vl), 0u, vl), vl));
        }
        else return rvv_ret<V>(__riscv_vfrdiv_vf_f64m1(__riscv_vfsqrt_v_f64m1(dx, vl), 1.0, vl));
    }
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x) noexcept {
    return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(rsqrt_<ISA, T, Raw>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(rsqrt_<ISA, T, Raw>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl)), src, mask, static_cast<std::size_t>(mask.vl));
    else
        return rvv_select_raw<T>(rsqrt_<ISA, T, Raw>(riscv_tag{}, x, vl), src, mask, vl);
}

template <arch::ISA ISA, std::floating_point T, bool Raw, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return rsqrt_<ISA, T, Raw>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
