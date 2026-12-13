#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ANYOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ANYOF_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        return (x.vl > 0) && (vl > 0);
    }
    else if constexpr (sizeof(T) == 1) return __riscv_vfirst_m_b8(rvv_to_pred<T>(x, vl), vl) >= 0;
    else if constexpr (sizeof(T) == 2) return __riscv_vfirst_m_b16(rvv_to_pred<T>(x, vl), vl) >= 0;
    else if constexpr (sizeof(T) == 4) return __riscv_vfirst_m_b32(rvv_to_pred<T>(x, vl), vl) >= 0;
    else return __riscv_vfirst_m_b64(rvv_to_pred<T>(x, vl), vl) >= 0;
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline bool any_of_(riscv_tag, M x) noexcept {
    return any_of_<ISA, T>(riscv_tag{}, x, rvv_vl_for<M, T>());
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M> && vla_pred_type<ControlMask>) {
        (void)vl;
        return (x.vl > 0) && (mask.vl > 0);
    }
    else if constexpr (vla_pred_type<ControlMask>) {
        (void)vl;
        return any_of_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    }
    else if constexpr (sizeof(T) == 1) return __riscv_vfirst_m_b8(__riscv_vmand_mm_b8(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl) >= 0;
    else if constexpr (sizeof(T) == 2) return __riscv_vfirst_m_b16(__riscv_vmand_mm_b16(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl) >= 0;
    else if constexpr (sizeof(T) == 4) return __riscv_vfirst_m_b32(__riscv_vmand_mm_b32(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl) >= 0;
    else return __riscv_vfirst_m_b64(__riscv_vmand_mm_b64(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl) >= 0;
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline bool any_of_(riscv_tag, M x, ControlMask mask) noexcept {
    if constexpr (vla_pred_type<ControlMask>)
        return any_of_<ISA, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return any_of_<ISA, T>(riscv_tag{}, x, mask, rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
