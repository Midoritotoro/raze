#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfdiv_vv_f32m1(rvv_f32(x), rvv_f32(y), vl));
    else return rvv_ret<V>(__riscv_vfdiv_vv_f64m1(rvv_f64(x), rvv_f64(y), vl));
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y) noexcept {
    return div_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    if constexpr (std::is_same_v<T, f32>) return rvv_ret<V>(__riscv_vfdiv_vf_f32m1(rvv_f32(x), static_cast<float>(y), vl));
    else return rvv_ret<V>(__riscv_vfdiv_vf_f64m1(rvv_f64(x), static_cast<double>(y), vl));
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y) noexcept {
    return div_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::integral T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        const auto sy = rvv_s8(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_i8m1(__riscv_vdiv_vv_i8m1(rvv_s8(x), sy, vl), 0, __riscv_vmseq_vx_i8m1_b8(sy, 0, vl), vl));
    }
    else if constexpr (sizeof(T) == 1) {
        const auto uy = rvv_u8(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_u8m1(__riscv_vdivu_vv_u8m1(rvv_u8(x), uy, vl), 0, __riscv_vmseq_vx_u8m1_b8(uy, 0, vl), vl));
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        const auto sy = rvv_s16(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_i16m1(__riscv_vdiv_vv_i16m1(rvv_s16(x), sy, vl), 0, __riscv_vmseq_vx_i16m1_b16(sy, 0, vl), vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto uy = rvv_u16(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_u16m1(__riscv_vdivu_vv_u16m1(rvv_u16(x), uy, vl), 0, __riscv_vmseq_vx_u16m1_b16(uy, 0, vl), vl));
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        const auto sy = rvv_s32(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_i32m1(__riscv_vdiv_vv_i32m1(rvv_s32(x), sy, vl), 0, __riscv_vmseq_vx_i32m1_b32(sy, 0, vl), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto uy = rvv_u32(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_u32m1(__riscv_vdivu_vv_u32m1(rvv_u32(x), uy, vl), 0, __riscv_vmseq_vx_u32m1_b32(uy, 0, vl), vl));
    }
    else if constexpr (std::is_signed_v<T>) {
        const auto sy = rvv_s64(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_i64m1(__riscv_vdiv_vv_i64m1(rvv_s64(x), sy, vl), 0, __riscv_vmseq_vx_i64m1_b64(sy, 0, vl), vl));
    }
    else {
        const auto uy = rvv_u64(y);
        return rvv_ret<V>(__riscv_vmerge_vxm_u64m1(__riscv_vdivu_vv_u64m1(rvv_u64(x), uy, vl), 0, __riscv_vmseq_vx_u64m1_b64(uy, 0, vl), vl));
    }
}

template <arch::ISA ISA, std::integral T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y) noexcept {
    return div_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::integral T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    using CElem = vla_c_elem_t<vla_norm_t<T>>;
    if (y == T(0)) return rvv_zero<V, T>(vl);
    const CElem sy = static_cast<CElem>(y);

    if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)      return rvv_ret<V>(__riscv_vdiv_vx_i8m1(rvv_s8(x), sy, vl));
    else if constexpr (sizeof(T) == 1)                        return rvv_ret<V>(__riscv_vdivu_vx_u8m1(rvv_u8(x), sy, vl));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vdiv_vx_i16m1(rvv_s16(x), sy, vl));
    else if constexpr (sizeof(T) == 2)                        return rvv_ret<V>(__riscv_vdivu_vx_u16m1(rvv_u16(x), sy, vl));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_ret<V>(__riscv_vdiv_vx_i32m1(rvv_s32(x), sy, vl));
    else if constexpr (sizeof(T) == 4)                        return rvv_ret<V>(__riscv_vdivu_vx_u32m1(rvv_u32(x), sy, vl));
    else if constexpr (std::is_signed_v<T>)                   return rvv_ret<V>(__riscv_vdiv_vx_i64m1(rvv_s64(x), sy, vl));
    else                                                      return rvv_ret<V>(__riscv_vdivu_vx_u64m1(rvv_u64(x), sy, vl));
}

template <arch::ISA ISA, std::integral T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y) noexcept {
    return div_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return div_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, V y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return div_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_selectz_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return div_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return rvv_select_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl)), src, mask, vl);
    else
        return rvv_select_raw<T>(div_<ISA, T>(riscv_tag{}, x, y, vl), src, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V div_(riscv_tag, V x, T y, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return div_<ISA, T>(riscv_tag{}, x, y, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return div_<ISA, T>(riscv_tag{}, x, y, mask, src, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
