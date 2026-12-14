#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmfge_vv_f32m1_b32(rvv_f32(x), rvv_f32(y), vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmfge_vv_f64m1_b64(rvv_f64(x), rvv_f64(y), vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vv_i8m1_b8(rvv_s8(x), rvv_s8(y), vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u8m1_b8(rvv_u8(x), rvv_u8(y), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vv_i16m1_b16(rvv_s16(x), rvv_s16(y), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u16m1_b16(rvv_u16(x), rvv_u16(y), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vv_i32m1_b32(rvv_s32(x), rvv_s32(y), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u32m1_b32(rvv_u32(x), rvv_u32(y), vl), vl);
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vv_i64m1_b64(rvv_s64(x), rvv_s64(y), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmsgeu_vv_u64m1_b64(rvv_u64(x), rvv_u64(y), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, V y) noexcept {
    return greater_equal_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmfge_vf_f32m1_b32(rvv_f32(x), y, vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmfge_vf_f64m1_b64(rvv_f64(x), y, vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vx_i8m1_b8(rvv_s8(x), static_cast<std::int8_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vx_u8m1_b8(rvv_u8(x), static_cast<std::uint8_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vx_i16m1_b16(rvv_s16(x), static_cast<std::int16_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vx_u16m1_b16(rvv_u16(x), static_cast<std::uint16_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vx_i32m1_b32(rvv_s32(x), static_cast<std::int32_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsgeu_vx_u32m1_b32(rvv_u32(x), static_cast<std::uint32_t>(y), vl), vl);
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsge_vx_i64m1_b64(rvv_s64(x), static_cast<std::int64_t>(y), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmsgeu_vx_u64m1_b64(rvv_u64(x), static_cast<std::uint64_t>(y), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, T y) noexcept {
    return greater_equal_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, T x, V y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) return rvv_from_pred<R, T>(__riscv_vmfle_vf_f32m1_b32(rvv_f32(y), x, vl), vl);
    else if constexpr (std::is_same_v<T, f64>) return rvv_from_pred<R, T>(__riscv_vmfle_vf_f64m1_b64(rvv_f64(y), x, vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsle_vx_i8m1_b8(rvv_s8(y), static_cast<std::int8_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsleu_vx_u8m1_b8(rvv_u8(y), static_cast<std::uint8_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsle_vx_i16m1_b16(rvv_s16(y), static_cast<std::int16_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsleu_vx_u16m1_b16(rvv_u16(y), static_cast<std::uint16_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsle_vx_i32m1_b32(rvv_s32(y), static_cast<std::int32_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return rvv_from_pred<R, T>(__riscv_vmsleu_vx_u32m1_b32(rvv_u32(y), static_cast<std::uint32_t>(x), vl), vl);
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) return rvv_from_pred<R, T>(__riscv_vmsle_vx_i64m1_b64(rvv_s64(y), static_cast<std::int64_t>(x), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmsleu_vx_u64m1_b64(rvv_u64(y), static_cast<std::uint64_t>(x), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, T x, V y) noexcept {
    return greater_equal_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(greater_equal_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, T y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(greater_equal_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, V x, T y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, T x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(greater_equal_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> greater_equal_(riscv_tag, T x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return greater_equal_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
