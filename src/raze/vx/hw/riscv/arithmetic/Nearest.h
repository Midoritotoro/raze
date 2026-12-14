#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_NEAREST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_NEAREST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/riscv/arithmetic/Ceil.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x, std::size_t vl) noexcept {
    return rvv_round_rm<T, __RISCV_FRM_RNE>(x, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x) noexcept {
    return nearest_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return nearest_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(nearest_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return nearest_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return nearest_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(nearest_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl)), src, mask, static_cast<std::size_t>(mask.vl));
    else
        return rvv_select_raw<T>(nearest_<ISA, T>(riscv_tag{}, x, vl), src, mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V nearest_(riscv_tag, V x, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return nearest_<ISA, T>(riscv_tag{}, x, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return nearest_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
