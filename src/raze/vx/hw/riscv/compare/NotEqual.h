#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_NOTEQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_NOTEQUAL_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmfne_vv_f32m1_b32(rvv_f32(x), rvv_f32(y), vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmfne_vv_f64m1_b64(rvv_f64(x), rvv_f64(y), vl), vl);
    else if constexpr (sizeof(T) == 1) return rvv_from_pred<R, T>(__riscv_vmsne_vv_u8m1_b8(rvv_u8(x), rvv_u8(y), vl), vl);
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<R, T>(__riscv_vmsne_vv_u16m1_b16(rvv_u16(x), rvv_u16(y), vl), vl);
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<R, T>(__riscv_vmsne_vv_u32m1_b32(rvv_u32(x), rvv_u32(y), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmsne_vv_u64m1_b64(rvv_u64(x), rvv_u64(y), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, V y) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmfne_vf_f32m1_b32(rvv_f32(x), y, vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmfne_vf_f64m1_b64(rvv_f64(x), y, vl), vl);
    else if constexpr (sizeof(T) == 1) return rvv_from_pred<R, T>(__riscv_vmsne_vx_u8m1_b8(rvv_u8(x), static_cast<std::uint8_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<R, T>(__riscv_vmsne_vx_u16m1_b16(rvv_u16(x), static_cast<std::uint16_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<R, T>(__riscv_vmsne_vx_u32m1_b32(rvv_u32(x), static_cast<std::uint32_t>(y), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmsne_vx_u64m1_b64(rvv_u64(x), static_cast<std::uint64_t>(y), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, T y) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, T x, V y, std::size_t vl) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, y, x, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, T x, V y) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, y, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return not_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(not_equal_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return not_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return not_equal_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, T y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return not_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(not_equal_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, V x, T y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return not_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return not_equal_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, T x, V y, M mask, std::size_t vl) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, y, x, mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> not_equal_(riscv_tag, T x, V y, M mask) noexcept {
    return not_equal_<ISA, T>(riscv_tag{}, y, x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
