#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V>
raze_nodiscard raze_always_inline rvv_mask_vec_t<T> greater_equal_(riscv_tag, V x, V y) noexcept {
    using R = rvv_mask_vec_t<T>;
    constexpr std::size_t vl = rvv_vl<T>();
    if constexpr (std::is_same_v<T, f32>)                        return rvv_from_pred<R, T>(__riscv_vmfge_vv_f32m1_b32(rvv_f32(x), rvv_f32(y), vl));
    else if constexpr (std::is_same_v<T, f64>)                   return rvv_from_pred<R, T>(__riscv_vmfge_vv_f64m1_b64(rvv_f64(x), rvv_f64(y), vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)    return rvv_from_pred<R, T>(__riscv_vmsge_vv_i8m1_b8(rvv_s8(x), rvv_s8(y), vl));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>)  return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u8m1_b8(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)    return rvv_from_pred<R, T>(__riscv_vmsge_vv_i16m1_b16(rvv_s16(x), rvv_s16(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>)  return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u16m1_b16(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)    return rvv_from_pred<R, T>(__riscv_vmsge_vv_i32m1_b32(rvv_s32(x), rvv_s32(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>)  return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u32m1_b32(rvv_u32(x), rvv_u32(y), vl));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)    return rvv_from_pred<R, T>(__riscv_vmsge_vv_i64m1_b64(rvv_s64(x), rvv_s64(y), vl));
    else                                                         return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u64m1_b64(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_intrin_type V, rvv_mask_type M>
raze_nodiscard raze_always_inline auto greater_equal_(riscv_tag, V x, V y, M mask) noexcept {
    return rvv_mask_and(greater_equal_<ISA, T>(riscv_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
