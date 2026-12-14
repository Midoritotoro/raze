#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_ZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_ZERO_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Construct.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T = u8>
raze_nodiscard raze_always_inline V zero_(riscv_tag) noexcept {
    if constexpr (rvv_sizeless_type<V>) {
        using Elem = vla_value_type_t<V>;
        const std::size_t vl = rvv_vlmax<Elem>();
        if constexpr (sizeof(Elem) == 1)      return rvv_ret<V>(__riscv_vmv_v_x_u8m1(0, vl));
        else if constexpr (sizeof(Elem) == 2) return rvv_ret<V>(__riscv_vmv_v_x_u16m1(0, vl));
        else if constexpr (sizeof(Elem) == 4) return rvv_ret<V>(__riscv_vmv_v_x_u32m1(0, vl));
        else                                   return rvv_ret<V>(__riscv_vmv_v_x_u64m1(0, vl));
    }
    else {
        return rvv_ret<V>(rvv_zero_u8(rvv_bytes_vl_for<V>()));
    }
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V zero_(riscv_tag, std::size_t vl) noexcept {
    if constexpr (sizeof(T) == 1)      return rvv_ret<V>(__riscv_vmv_v_x_u8m1(0, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vmv_v_x_u16m1(0, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vmv_v_x_u32m1(0, vl));
    else                               return rvv_ret<V>(__riscv_vmv_v_x_u64m1(0, vl));
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V zero_(riscv_tag, M) noexcept {
    return zero_<ISA, V, T>(riscv_tag{});
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V zero_(riscv_tag, M mask, V src, std::size_t vl) noexcept {
    return rvv_select_raw<T>(zero_<ISA, V, T>(riscv_tag{}, vl), src, mask, vl);
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V zero_(riscv_tag, M mask, V src) noexcept {
    return zero_<ISA, V, T>(riscv_tag{}, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
