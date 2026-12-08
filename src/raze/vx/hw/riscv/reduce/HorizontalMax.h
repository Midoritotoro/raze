#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_HORIZONTALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_HORIZONTALMAX_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_max_(riscv_tag, V x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t fx = rvv_f32(x);
        return __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredmax_vs_f32m1_f32m1(fx, fx, vl));
    }
    else if constexpr (std::is_same_v<T, f64>) {
        const vfloat64m1_t dx = rvv_f64(x);
        return __riscv_vfmv_f_s_f64m1_f64(__riscv_vfredmax_vs_f64m1_f64m1(dx, dx, vl));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        const vint8m1_t s = rvv_s8(x);
        return static_cast<T>(__riscv_vmv_x_s_i8m1_i8(__riscv_vredmax_vs_i8m1_i8m1(s, s, vl)));
    }
    else if constexpr (sizeof(T) == 1) {
        const vuint8m1_t u = rvv_u8(x);
        return static_cast<T>(__riscv_vmv_x_s_u8m1_u8(__riscv_vredmaxu_vs_u8m1_u8m1(u, u, vl)));
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        const vint16m1_t s = rvv_s16(x);
        return static_cast<T>(__riscv_vmv_x_s_i16m1_i16(__riscv_vredmax_vs_i16m1_i16m1(s, s, vl)));
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t u = rvv_u16(x);
        return static_cast<T>(__riscv_vmv_x_s_u16m1_u16(__riscv_vredmaxu_vs_u16m1_u16m1(u, u, vl)));
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        const vint32m1_t s = rvv_s32(x);
        return math::bit_cast<T>(__riscv_vmv_x_s_i32m1_i32(__riscv_vredmax_vs_i32m1_i32m1(s, s, vl)));
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t u = rvv_u32(x);
        return math::bit_cast<T>(__riscv_vmv_x_s_u32m1_u32(__riscv_vredmaxu_vs_u32m1_u32m1(u, u, vl)));
    }
    else if constexpr (std::is_signed_v<T>) {
        const vint64m1_t s = rvv_s64(x);
        return math::bit_cast<T>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredmax_vs_i64m1_i64m1(s, s, vl)));
    }
    else {
        const vuint64m1_t u = rvv_u64(x);
        return math::bit_cast<T>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredmaxu_vs_u64m1_u64m1(u, u, vl)));
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(riscv_tag, V x, M mask) noexcept {
    return horizontal_max_<ISA, T>(riscv_tag{}, rvv_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(riscv_tag, V x, M mask, V src) noexcept {
    return horizontal_max_<ISA, T>(riscv_tag{}, rvv_select_raw<T>(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
