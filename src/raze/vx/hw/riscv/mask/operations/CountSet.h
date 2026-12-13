#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_COUNTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_COUNTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 count_set_(riscv_tag, M x, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        return static_cast<i32>(x.vl);
    }
    else if constexpr (sizeof(T) == 1) return static_cast<i32>(__riscv_vcpop_m_b8(rvv_to_pred<T>(x, vl), vl));
    else if constexpr (sizeof(T) == 2) return static_cast<i32>(__riscv_vcpop_m_b16(rvv_to_pred<T>(x, vl), vl));
    else if constexpr (sizeof(T) == 4) return static_cast<i32>(__riscv_vcpop_m_b32(rvv_to_pred<T>(x, vl), vl));
    else return static_cast<i32>(__riscv_vcpop_m_b64(rvv_to_pred<T>(x, vl), vl));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 count_set_(riscv_tag, M x) noexcept {
    return count_set_<ISA, N, T>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 count_set_(riscv_tag, M x, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M> && vla_pred_type<ControlMask>) {
        (void)vl;
        const std::size_t xv = static_cast<std::size_t>(x.vl);
        const std::size_t mv = static_cast<std::size_t>(mask.vl);
        return static_cast<i32>(xv < mv ? xv : mv);
    }
    else if constexpr (vla_pred_type<ControlMask>) {
        (void)vl;
        return count_set_<ISA, N, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    }
    else if constexpr (sizeof(T) == 1) return static_cast<i32>(__riscv_vcpop_m_b8(__riscv_vmand_mm_b8(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl));
    else if constexpr (sizeof(T) == 2) return static_cast<i32>(__riscv_vcpop_m_b16(__riscv_vmand_mm_b16(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl));
    else if constexpr (sizeof(T) == 4) return static_cast<i32>(__riscv_vcpop_m_b32(__riscv_vmand_mm_b32(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl));
    else return static_cast<i32>(__riscv_vcpop_m_b64(__riscv_vmand_mm_b64(rvv_to_pred<T>(x, vl), rvv_to_pred<T>(mask, vl), vl), vl));
}

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 count_set_(riscv_tag, M x, ControlMask mask) noexcept {
    if constexpr (vla_pred_type<ControlMask>)
        return count_set_<ISA, N, T>(riscv_tag{}, x, static_cast<std::size_t>(mask.vl));
    else
        return count_set_<ISA, N, T>(riscv_tag{}, x, mask, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
