#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_SUB_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_SUB_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsub_vv_f32m1(rvv_f32(x), rvv_f32(y), vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfsub_vv_f64m1(rvv_f64(x), rvv_f64(y), vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsub_vv_u8m1(rvv_u8(x), rvv_u8(y), vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsub_vv_u16m1(rvv_u16(x), rvv_u16(y), vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsub_vv_u32m1(rvv_u32(x), rvv_u32(y), vl));
    else return rvv_ret<V>(__riscv_vsub_vv_u64m1(rvv_u64(x), rvv_u64(y), vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y) noexcept {
    return sub_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    using CElem = vla_c_elem_t<vla_norm_t<T>>;
    const CElem sy = static_cast<CElem>(y);

    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsub_vf_f32m1(rvv_f32(x), sy, vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfsub_vf_f64m1(rvv_f64(x), sy, vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsub_vx_i8m1(rvv_s8(x), sy, vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsub_vx_u8m1(rvv_u8(x), sy, vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsub_vx_i16m1(rvv_s16(x), sy, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsub_vx_u16m1(rvv_u16(x), sy, vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsub_vx_i32m1(rvv_s32(x), sy, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsub_vx_u32m1(rvv_u32(x), sy, vl));
    else if constexpr (std::is_signed_v<T>) return rvv_ret<V>(__riscv_vsub_vx_i64m1(rvv_s64(x), sy, vl));
    else return rvv_ret<V>(__riscv_vsub_vx_u64m1(rvv_u64(x), sy, vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y) noexcept {
    return sub_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y, std::size_t vl) noexcept {
    using CElem = vla_c_elem_t<vla_norm_t<T>>;
    const CElem sx = static_cast<CElem>(x);

    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfrsub_vf_f32m1(rvv_f32(y), sx, vl));
    else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfrsub_vf_f64m1(rvv_f64(y), sx, vl));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vrsub_vx_i8m1(rvv_s8(y), sx, vl));
    else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vrsub_vx_u8m1(rvv_u8(y), sx, vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vrsub_vx_i16m1(rvv_s16(y), sx, vl));
    else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vrsub_vx_u16m1(rvv_u16(y), sx, vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vrsub_vx_i32m1(rvv_s32(y), sx, vl));
    else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vrsub_vx_u32m1(rvv_u32(y), sx, vl));
    else if constexpr (std::is_signed_v<T>) return rvv_ret<V>(__riscv_vrsub_vx_i64m1(rvv_s64(y), sx, vl));
    else return rvv_ret<V>(__riscv_vrsub_vx_u64m1(rvv_u64(y), sx, vl));
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y) noexcept {
    return sub_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);
        if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfsub_vv_f32m1_tu(rvv_f32(src), rvv_f32(x), rvv_f32(y), mvl));
        else if constexpr (std::is_same_v<T, f64>) return rvv_ret<V>(__riscv_vfsub_vv_f64m1_tu(rvv_f64(src), rvv_f64(x), rvv_f64(y), mvl));
        else if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vsub_vv_u8m1_tu(rvv_u8(src), rvv_u8(x), rvv_u8(y), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vsub_vv_u16m1_tu(rvv_u16(src), rvv_u16(x), rvv_u16(y), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vsub_vv_u32m1_tu(rvv_u32(src), rvv_u32(x), rvv_u32(y), mvl));
        else return rvv_ret<V>(__riscv_vsub_vv_u64m1_tu(rvv_u64(src), rvv_u64(x), rvv_u64(y), mvl));
    }
    else {
        return rvv_select_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, V y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, V x, T y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(sub_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V sub_(riscv_tag, T x, V y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return sub_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
