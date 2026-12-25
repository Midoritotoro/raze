#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_SATURATED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_SATURATED_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V add_sat_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfadd_vv_f32m1(rvv_f32(x), rvv_f32(y), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfadd_vv_f64m1(rvv_f64(x), rvv_f64(y), vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsadd_vv_i8m1(rvv_s8(x), rvv_s8(y), vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsaddu_vv_u8m1(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsadd_vv_i16m1(rvv_s16(x), rvv_s16(y), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsaddu_vv_u16m1(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsadd_vv_i32m1(rvv_s32(x), rvv_s32(y), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsaddu_vv_u32m1(rvv_u32(x), rvv_u32(y), vl));
    else if constexpr (std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsadd_vv_i64m1(rvv_s64(x), rvv_s64(y), vl));
    else return rvv_ret<V>(__riscv_vsaddu_vv_u64m1(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_sat_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsub_vv_f32m1(rvv_f32(x), rvv_f32(y), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfsub_vv_f64m1(rvv_f64(x), rvv_f64(y), vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vssub_vv_i8m1(rvv_s8(x), rvv_s8(y), vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vssubu_vv_u8m1(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vssub_vv_i16m1(rvv_s16(x), rvv_s16(y), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vssubu_vv_u16m1(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vssub_vv_i32m1(rvv_s32(x), rvv_s32(y), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vssubu_vv_u32m1(rvv_u32(x), rvv_u32(y), vl));
    else if constexpr (std::is_signed_v<T>) return rvv_ret<V>(__riscv_vssub_vv_i64m1(rvv_s64(x), rvv_s64(y), vl));
    else return rvv_ret<V>(__riscv_vssubu_vv_u64m1(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V add_sat_(riscv_tag, V x, V y) noexcept { return add_sat_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>()); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_sat_(riscv_tag, V x, V y) noexcept { return sub_sat_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>()); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V mul_sat_(riscv_tag, V x, V y) noexcept { return mul_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_sat_(riscv_tag, V x, V y) noexcept { return div_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_sat_(riscv_tag, V x, T y) noexcept { return div_sat_<ISA, T>(cpu_tag{}, x, y); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V negate_sat_(riscv_tag, V x) noexcept { return negate_sat_<ISA, T>(cpu_tag{}, x); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V abs_sat_(riscv_tag, V x) noexcept { return abs_sat_<ISA, T>(cpu_tag{}, x); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V fma_sat_(riscv_tag, V x, V y, V z) noexcept { return fma_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V fms_sat_(riscv_tag, V x, V y, V z) noexcept { return fms_sat_<ISA, T>(cpu_tag{}, x, y, z); }
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(riscv_tag, V x, u32 shift) noexcept { return left_shift_sat_<ISA, T>(cpu_tag{}, x, shift); }

#define RAZE_RVV_SAT_MASK_B(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask) noexcept {                              \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y);                                   \
    else return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y), mask, rvv_vl_for<V, T>());                \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, M mask, V src) noexcept {                       \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y);                                   \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y), src, mask, rvv_vl_for<V, T>());            \
}
#define RAZE_RVV_SAT_MASK_U(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask) noexcept {                                   \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x);                                      \
    else return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x), mask, rvv_vl_for<V, T>());                   \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, M mask, V src) noexcept {                            \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x);                                      \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x), src, mask, rvv_vl_for<V, T>());               \
}
#define RAZE_RVV_SAT_MASK_T(NAME)                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z, M mask) noexcept {                         \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y, z);                                \
    else return rvv_selectz_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, z), mask, rvv_vl_for<V, T>());             \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>                          \
raze_nodiscard raze_always_inline V NAME(riscv_tag, V x, V y, V z, M mask, V src) noexcept {                  \
    if constexpr (vla_pred_type<M>) return NAME<ISA, T>(riscv_tag{}, x, y, z);                                \
    else return rvv_select_raw<T>(NAME<ISA, T>(riscv_tag{}, x, y, z), src, mask, rvv_vl_for<V, T>());         \
}

RAZE_RVV_SAT_MASK_B(add_sat_) RAZE_RVV_SAT_MASK_B(sub_sat_) RAZE_RVV_SAT_MASK_B(mul_sat_) RAZE_RVV_SAT_MASK_B(div_sat_)
RAZE_RVV_SAT_MASK_U(negate_sat_) RAZE_RVV_SAT_MASK_U(abs_sat_)
RAZE_RVV_SAT_MASK_T(fma_sat_) RAZE_RVV_SAT_MASK_T(fms_sat_)

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(riscv_tag, V x, u32 shift, M mask) noexcept {
    if constexpr (vla_pred_type<M>) return left_shift_sat_<ISA, T>(riscv_tag{}, x, shift);
    else return rvv_selectz_raw<T>(left_shift_sat_<ISA, T>(riscv_tag{}, x, shift), mask, rvv_vl_for<V, T>());
}
template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(riscv_tag, V x, u32 shift, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>) return left_shift_sat_<ISA, T>(riscv_tag{}, x, shift);
    else return rvv_select_raw<T>(left_shift_sat_<ISA, T>(riscv_tag{}, x, shift), src, mask, rvv_vl_for<V, T>());
}

#undef RAZE_RVV_SAT_MASK_B
#undef RAZE_RVV_SAT_MASK_U
#undef RAZE_RVV_SAT_MASK_T

__RAZE_VX_NAMESPACE_END
#endif
#endif
