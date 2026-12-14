#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISZERO_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_zero_(riscv_tag, V x, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmsne_vx_u32m1_b32(
        __riscv_vand_vx_u32m1(__riscv_vfclass_v_u32m1(rvv_f32(x), vl), 0x018u, vl), 0u, vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(
        __riscv_vfclass_v_u64m1(rvv_f64(x), vl), 0x018ull, vl), 0ull, vl), vl);
    else if constexpr (sizeof(T) == 1) return rvv_from_pred<R, T>(__riscv_vmseq_vx_u8m1_b8(rvv_u8(x), 0u, vl), vl);
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<R, T>(__riscv_vmseq_vx_u16m1_b16(rvv_u16(x), 0u, vl), vl);
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<R, T>(__riscv_vmseq_vx_u32m1_b32(rvv_u32(x), 0u, vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmseq_vx_u64m1_b64(rvv_u64(x), 0ull, vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_zero_(riscv_tag, V x) noexcept {
    return is_zero_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_zero_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_zero_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(is_zero_<ISA, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_zero_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_zero_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return is_zero_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
