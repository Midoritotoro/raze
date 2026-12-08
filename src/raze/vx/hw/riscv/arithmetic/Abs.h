#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        return rvv_ret<V>(__riscv_vfabs_v_f32m1(rvv_f32(x), vl));
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return rvv_ret<V>(__riscv_vfabs_v_f64m1(rvv_f64(x), vl));
    }
    else if constexpr (std::is_unsigned_v<T>) {
        return x;
    }
    else if constexpr (sizeof(T) == 1) {
        const vint8m1_t sx = rvv_s8(x);
        return rvv_ret<V>(__riscv_vmax_vv_i8m1(sx, __riscv_vneg_v_i8m1(sx, vl), vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const vint16m1_t sx = rvv_s16(x);
        return rvv_ret<V>(__riscv_vmax_vv_i16m1(sx, __riscv_vneg_v_i16m1(sx, vl), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vint32m1_t sx = rvv_s32(x);
        return rvv_ret<V>(__riscv_vmax_vv_i32m1(sx, __riscv_vneg_v_i32m1(sx, vl), vl));
    }
    else {
        const vint64m1_t sx = rvv_s64(x);
        return rvv_ret<V>(__riscv_vmax_vv_i64m1(sx, __riscv_vneg_v_i64m1(sx, vl), vl));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask) noexcept {
    return rvv_selectz_raw(abs_<ISA, T>(riscv_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V abs_(riscv_tag, V x, M mask, V src) noexcept {
    return rvv_select_raw<T>(abs_<ISA, T>(riscv_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
