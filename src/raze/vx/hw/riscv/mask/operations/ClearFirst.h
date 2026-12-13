#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARFIRST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_first_(riscv_tag, M x, std::size_t vl) noexcept {
    using R = std::conditional_t<vla_pred_type<M>, rvv_pred_t<T>, M>;

    if constexpr (sizeof(T) == 1) {
        const auto px = rvv_to_pred<T>(x, vl);
        return rvv_from_pred<R, T>(__riscv_vmandn_mm_b8(px, __riscv_vmsif_m_b8(px, vl), vl), vl);
    }
    else if constexpr (sizeof(T) == 2) {
        const auto px = rvv_to_pred<T>(x, vl);
        return rvv_from_pred<R, T>(__riscv_vmandn_mm_b16(px, __riscv_vmsif_m_b16(px, vl), vl), vl);
    }
    else if constexpr (sizeof(T) == 4) {
        const auto px = rvv_to_pred<T>(x, vl);
        return rvv_from_pred<R, T>(__riscv_vmandn_mm_b32(px, __riscv_vmsif_m_b32(px, vl), vl), vl);
    }
    else {
        const auto px = rvv_to_pred<T>(x, vl);
        return rvv_from_pred<R, T>(__riscv_vmandn_mm_b64(px, __riscv_vmsif_m_b64(px, vl), vl), vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_first_(riscv_tag, M x) noexcept {
    return clear_first_<ISA, T, N, Unsafe>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
