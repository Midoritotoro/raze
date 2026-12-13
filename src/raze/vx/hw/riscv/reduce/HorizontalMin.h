#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_HORIZONTALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_HORIZONTALMIN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return __riscv_vfmv_f_s_f32m1_f32(__riscv_vfredmin_vs_f32m1_f32m1(rvv_f32(x), rvv_f32(x), vl));
    else if constexpr (std::is_same_v<T, f64>) return __riscv_vfmv_f_s_f64m1_f64(__riscv_vfredmin_vs_f64m1_f64m1(rvv_f64(x), rvv_f64(x), vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return static_cast<T>(__riscv_vmv_x_s_i8m1_i8(__riscv_vredmin_vs_i8m1_i8m1(rvv_s8(x), rvv_s8(x), vl)));
    else if constexpr (sizeof(T) == 1) return static_cast<T>(__riscv_vmv_x_s_u8m1_u8(__riscv_vredminu_vs_u8m1_u8m1(rvv_u8(x), rvv_u8(x), vl)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return static_cast<T>(__riscv_vmv_x_s_i16m1_i16(__riscv_vredmin_vs_i16m1_i16m1(rvv_s16(x), rvv_s16(x), vl)));
    else if constexpr (sizeof(T) == 2) return static_cast<T>(__riscv_vmv_x_s_u16m1_u16(__riscv_vredminu_vs_u16m1_u16m1(rvv_u16(x), rvv_u16(x), vl)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return math::bit_cast<T>(__riscv_vmv_x_s_i32m1_i32(__riscv_vredmin_vs_i32m1_i32m1(rvv_s32(x), rvv_s32(x), vl)));
    else if constexpr (sizeof(T) == 4) return math::bit_cast<T>(__riscv_vmv_x_s_u32m1_u32(__riscv_vredminu_vs_u32m1_u32m1(rvv_u32(x), rvv_u32(x), vl)));
    else if constexpr (std::is_signed_v<T>) return math::bit_cast<T>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredmin_vs_i64m1_i64m1(rvv_s64(x), rvv_s64(x), vl)));
    else return math::bit_cast<T>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredminu_vs_u64m1_u64m1(rvv_u64(x), rvv_u64(x), vl)));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x) noexcept {
    return horizontal_min_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        return horizontal_min_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    }
    else {
        return horizontal_min_<ISA, T>(riscv_tag{}, rvv_selectz_raw<T>(x, mask, vl), vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return horizontal_min_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return horizontal_min_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    return horizontal_min_<ISA, T>(riscv_tag{}, rvv_select_raw<T>(x, src, mask, vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(riscv_tag, V x, M mask, V src) noexcept {
    return horizontal_min_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
