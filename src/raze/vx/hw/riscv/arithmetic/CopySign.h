#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsgnj_vv_f32m1(rvv_f32(mag), rvv_f32(sgn), vl));
    else                                  return rvv_ret<V>(__riscv_vfsgnj_vv_f64m1(rvv_f64(mag), rvv_f64(sgn), vl));
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask) noexcept {
    return rvv_selectz_raw(copysign_<ISA, T>(riscv_tag{}, mag, sgn), mask);
}

template <arch::ISA ISA, std::floating_point T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V copysign_(riscv_tag, V mag, V sgn, M mask, V src) noexcept {
    return rvv_select_raw<T>(copysign_<ISA, T>(riscv_tag{}, mag, sgn), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
