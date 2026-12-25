#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKNOT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (rvv_bool_type<M> || vla_pred_type<M>) {
        const auto px = rvv_to_pred<T>(x, vl);

        if constexpr (sizeof(T) == 1)      return __riscv_vmnot_m_b8(px, vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmnot_m_b16(px, vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmnot_m_b32(px, vl);
        else                               return __riscv_vmnot_m_b64(px, vl);
    }
    else {
        return rvv_ret<M>(__riscv_vnot_v_u8m1(rvv_u8(x), vl * sizeof(T)));
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x) noexcept {
    return mask_not_<ISA, N, T>(riscv_tag{}, x, rvv_vl_for<M, T>());
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    return rvv_mask_and<T>(mask_not_<ISA, N, T>(riscv_tag{}, x, vl), mask, vl);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x, ControlMask mask) noexcept {
    return mask_not_<ISA, N, T>(riscv_tag{}, x, mask, rvv_vl_for<M, T>());
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x, ControlMask mask, S src, std::size_t vl) noexcept {
    const auto res = mask_not_<ISA, N, T>(riscv_tag{}, x, vl);

    if constexpr (rvv_bool_type<decltype(res)> || vla_pred_type<decltype(res)> || rvv_bool_type<S> || vla_pred_type<S>) {
        const auto pr = rvv_to_pred<T>(res, vl);
        const auto ps = rvv_to_pred<T>(src, vl);
        const auto pm = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1)      return __riscv_vmor_mm_b8(__riscv_vmand_mm_b8(pr, pm, vl), __riscv_vmandn_mm_b8(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmor_mm_b16(__riscv_vmand_mm_b16(pr, pm, vl), __riscv_vmandn_mm_b16(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmor_mm_b32(__riscv_vmand_mm_b32(pr, pm, vl), __riscv_vmandn_mm_b32(ps, pm, vl), vl);
        else                               return __riscv_vmor_mm_b64(__riscv_vmand_mm_b64(pr, pm, vl), __riscv_vmandn_mm_b64(ps, pm, vl), vl);
    }
    else {
        return rvv_select_raw<T>(res, src, mask, vl);
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_not_(riscv_tag, M x, ControlMask mask, S src) noexcept {
    return mask_not_<ISA, N, T>(riscv_tag{}, x, mask, src, rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
