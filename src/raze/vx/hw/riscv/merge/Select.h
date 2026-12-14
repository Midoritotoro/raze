#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MERGE_SELECT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, V src, M mask, std::size_t vl) noexcept {
    return rvv_select_raw<T>(x, src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, V src, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return select_<ISA, T>(riscv_tag{}, x, src, mask, static_cast<std::size_t>(mask.vl));
    else
        return select_<ISA, T>(riscv_tag{}, x, src, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    return rvv_selectz_raw<T>(x, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V select_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return x;
    else
        return select_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
