#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_REDUCEADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_REDUCE_REDUCEADD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x, std::size_t vl) noexcept {
    using R = reduce_type<T>;
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (std::is_same_v<R, f32>) return static_cast<R>(__riscv_vfmv_f_s_f32m1_f32(__riscv_vfredosum_vs_f32m1_f32m1(rvv_f32(x), __riscv_vfmv_s_f_f32m1(0.0f, 1), vl)));
        else return static_cast<R>(__riscv_vfmv_f_s_f64m1_f64(__riscv_vfwredosum_vs_f32m1_f64m1(rvv_f32(x), __riscv_vfmv_s_f_f64m1(0.0, 1), vl)));
    }
    else if constexpr (std::is_same_v<T, f64>) return static_cast<R>(__riscv_vfmv_f_s_f64m1_f64(__riscv_vfredosum_vs_f64m1_f64m1(rvv_f64(x), __riscv_vfmv_s_f_f64m1(0.0, 1), vl)));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return static_cast<R>(__riscv_vmv_x_s_i32m1_i32(__riscv_vwredsum_vs_i16m2_i32m1(__riscv_vsext_vf2_i16m2(rvv_s8(x), vl), __riscv_vmv_s_x_i32m1(0, 1), vl)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return static_cast<R>(__riscv_vmv_x_s_u32m1_u32(__riscv_vwredsumu_vs_u16m2_u32m1(__riscv_vzext_vf2_u16m2(rvv_u8(x), vl), __riscv_vmv_s_x_u32m1(0u, 1), vl)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return static_cast<R>(__riscv_vmv_x_s_i32m1_i32(__riscv_vwredsum_vs_i16m1_i32m1(rvv_s16(x), __riscv_vmv_s_x_i32m1(0, 1), vl)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return static_cast<R>(__riscv_vmv_x_s_u32m1_u32(__riscv_vwredsumu_vs_u16m1_u32m1(rvv_u16(x), __riscv_vmv_s_x_u32m1(0u, 1), vl)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return static_cast<R>(__riscv_vmv_x_s_i64m1_i64(__riscv_vwredsum_vs_i32m1_i64m1(rvv_s32(x), __riscv_vmv_s_x_i64m1(0, 1), vl)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return static_cast<R>(__riscv_vmv_x_s_u64m1_u64(__riscv_vwredsumu_vs_u32m1_u64m1(rvv_u32(x), __riscv_vmv_s_x_u64m1(0ull, 1), vl)));
    else if constexpr (std::is_signed_v<T>) return static_cast<R>(__riscv_vmv_x_s_i64m1_i64(__riscv_vredsum_vs_i64m1_i64m1(rvv_s64(x), __riscv_vmv_s_x_i64m1(0, 1), vl)));
    else return static_cast<R>(__riscv_vmv_x_s_u64m1_u64(__riscv_vredsum_vs_u64m1_u64m1(rvv_u64(x), __riscv_vmv_s_x_u64m1(0ull, 1), vl)));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x) noexcept {
    return reduce_add_<ISA, T>(riscv_tag{}, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        return reduce_add_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    }
    else {
        return reduce_add_<ISA, T>(riscv_tag{}, rvv_selectz_raw<T>(x, mask, vl), vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return reduce_add_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return reduce_add_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x, M mask, V src, std::size_t vl) noexcept {
    return reduce_add_<ISA, T>(riscv_tag{}, rvv_select_raw<T>(x, src, mask, vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(riscv_tag, V x, M mask, V src) noexcept {
    return reduce_add_<ISA, T>(riscv_tag{}, x, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
