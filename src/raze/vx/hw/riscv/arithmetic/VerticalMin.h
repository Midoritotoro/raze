#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_VERTICALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_VERTICALMIN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline V vertical_min_(riscv_tag, V x, V y) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>) {
        const vfloat32m1_t fx = rvv_f32(x);
        const vfloat32m1_t fy = rvv_f32(y);
        return rvv_ret<V>(__riscv_vmerge_vvm_f32m1(fx, fy, __riscv_vmfgt_vv_f32m1_b32(fx, fy, vl), vl));
    }
    else if constexpr (std::is_same_v<T, f64>) {
        const vfloat64m1_t dx = rvv_f64(x);
        const vfloat64m1_t dy = rvv_f64(y);
        return rvv_ret<V>(__riscv_vmerge_vvm_f64m1(dx, dy, __riscv_vmfgt_vv_f64m1_b64(dx, dy, vl), vl));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)   return rvv_ret<V>(__riscv_vmin_vv_i8m1(rvv_s8(x), rvv_s8(y), vl));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return rvv_ret<V>(__riscv_vminu_vv_u8m1(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)   return rvv_ret<V>(__riscv_vmin_vv_i16m1(rvv_s16(x), rvv_s16(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return rvv_ret<V>(__riscv_vminu_vv_u16m1(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)   return rvv_ret<V>(__riscv_vmin_vv_i32m1(rvv_s32(x), rvv_s32(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return rvv_ret<V>(__riscv_vminu_vv_u32m1(rvv_u32(x), rvv_u32(y), vl));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)   return rvv_ret<V>(__riscv_vmin_vv_i64m1(rvv_s64(x), rvv_s64(y), vl));
    else                                                        return rvv_ret<V>(__riscv_vminu_vv_u64m1(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(riscv_tag, V x, V y, M mask) noexcept {
    return rvv_selectz_raw(vertical_min_<ISA, T>(riscv_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline V vertical_min_(riscv_tag, V x, V y, M mask, V src) noexcept {
    return rvv_select_raw<T>(vertical_min_<ISA, T>(riscv_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
