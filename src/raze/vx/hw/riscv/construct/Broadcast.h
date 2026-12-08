#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_CONSTRUCT_BROADCAST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Construct.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>)      return rvv_ret<V>(__riscv_vfmv_v_f_f32m1(val, vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfmv_v_f_f64m1(val, vl));
    else if constexpr (sizeof(T) == 1)         return rvv_ret<V>(__riscv_vmv_v_x_u8m1(static_cast<u8>(val), vl));
    else if constexpr (sizeof(T) == 2)         return rvv_ret<V>(__riscv_vmv_v_x_u16m1(math::bit_cast<u16>(val), vl));
    else if constexpr (sizeof(T) == 4)         return rvv_ret<V>(__riscv_vmv_v_x_u32m1(math::bit_cast<u32>(val), vl));
    else                                       return rvv_ret<V>(__riscv_vmv_v_x_u64m1(math::bit_cast<u64>(val), vl));
}

template <arch::ISA ISA, rvv_intrin_type V, rvv_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask) noexcept {
    return rvv_selectz_raw(broadcast_<ISA, V>(riscv_tag{}, val), mask);
}

template <arch::ISA ISA, rvv_intrin_type V, rvv_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(riscv_tag, T val, M mask, V src) noexcept {
    return rvv_select_raw<T>(broadcast_<ISA, V>(riscv_tag{}, val), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
