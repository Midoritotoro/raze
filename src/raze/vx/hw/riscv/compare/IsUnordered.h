#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_COMPARE_ISUNORDERED_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, V y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) {
        const auto fx = rvv_f32(x);
        const auto fy = rvv_f32(y);
        const auto unord = __riscv_vmor_mm_b32(__riscv_vmfne_vv_f32m1_b32(fx, fx, vl),
            __riscv_vmfne_vv_f32m1_b32(fy, fy, vl), vl);
        return rvv_from_pred<R, T>(unord, vl);
    }
    else {
        const auto dx = rvv_f64(x);
        const auto dy = rvv_f64(y);
        const auto unord = __riscv_vmor_mm_b64(__riscv_vmfne_vv_f64m1_b64(dx, dx, vl),
            __riscv_vmfne_vv_f64m1_b64(dy, dy, vl), vl);
        return rvv_from_pred<R, T>(unord, vl);
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, V y) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, T y, std::size_t vl) noexcept {
    using R = rvv_mask_return_t<V, T>;

    if constexpr (std::is_same_v<T, f32>) {
        const auto fx = rvv_f32(x);
        return rvv_from_pred<R, T>((y != y) ? __riscv_vmset_m_b32(vl) : __riscv_vmfne_vv_f32m1_b32(fx, fx, vl), vl);
    }
    else {
        const auto dx = rvv_f64(x);
        return rvv_from_pred<R, T>((y != y) ? __riscv_vmset_m_b64(vl) : __riscv_vmfne_vv_f64m1_b64(dx, dx, vl), vl);
    }
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, T y) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, x, y, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, T x, V y, std::size_t vl) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, y, x, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, T x, V y) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, y, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, V y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(is_unordered_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, V y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, T y, M mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return rvv_mask_and<T>(is_unordered_<ISA, T>(riscv_tag{}, x, y, vl), mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, V x, T y, M mask) noexcept {
    if constexpr (vla_pred_type<M>)
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, static_cast<std::size_t>(mask.vl));
    else
        return is_unordered_<ISA, T>(riscv_tag{}, x, y, mask, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, T x, V y, M mask, std::size_t vl) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, y, x, mask, vl);
}

template <arch::ISA ISA, std::floating_point T, rvv_any_vec_type V, rvv_any_mask_type M>
raze_nodiscard raze_always_inline rvv_mask_return_t<V, T> is_unordered_(riscv_tag, T x, V y, M mask) noexcept {
    return is_unordered_<ISA, T>(riscv_tag{}, y, x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
