#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_FNMS_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/riscv/arithmetic/Add.h>
#include <src/raze/vx/hw/riscv/arithmetic/Mul.h>
#include <src/raze/vx/hw/riscv/arithmetic/Negate.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfnmadd_vv_f32m1(rvv_f32(x), rvv_f32(y), rvv_f32(z), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfnmadd_vv_f64m1(rvv_f64(x), rvv_f64(y), rvv_f64(z), vl));
    else return negate_<ISA, T>(riscv_tag{}, add_<ISA, T>(riscv_tag{}, mul_<ISA, T>(riscv_tag{}, x, y, vl), z, vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z) noexcept {
    return fnms_<ISA, T>(riscv_tag{}, x, y, z, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return fnms_<ISA, T>(riscv_tag{}, x, y, z, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(fnms_<ISA, T>(riscv_tag{}, x, y, z, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return fnms_<ISA, T>(riscv_tag{}, x, y, z, static_cast<std::size_t>(mask.vl));
    else
        return fnms_<ISA, T>(riscv_tag{}, x, y, z, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(fnms_<ISA, T>(riscv_tag{}, x, y, z, static_cast<std::size_t>(mask.vl)), src, mask, static_cast<std::size_t>(mask.vl));
    else
        return rvv_select_raw<T>(fnms_<ISA, T>(riscv_tag{}, x, y, z, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V fnms_(riscv_tag, V x, V y, V z, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return fnms_<ISA, T>(riscv_tag{}, x, y, z, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return fnms_<ISA, T>(riscv_tag{}, x, y, z, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
