#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_any_mask_type M>
raze_nodiscard raze_always_inline M mask_zero_(riscv_tag) noexcept {
    if constexpr (vla_pred_type<M>) {
        return M{ 0 };
    }
    else if constexpr (rvv_bool_type<M>) {
        if constexpr (std::same_as<M, vbool1_t>)       return __riscv_vmclr_m_b1(__riscv_vsetvlmax_e8m8());
        else if constexpr (std::same_as<M, vbool2_t>)  return __riscv_vmclr_m_b2(__riscv_vsetvlmax_e8m4());
        else if constexpr (std::same_as<M, vbool4_t>)  return __riscv_vmclr_m_b4(__riscv_vsetvlmax_e8m2());
        else if constexpr (std::same_as<M, vbool8_t>)  return __riscv_vmclr_m_b8(__riscv_vsetvlmax_e8m1());
        else if constexpr (std::same_as<M, vbool16_t>) return __riscv_vmclr_m_b16(__riscv_vsetvlmax_e16m1());
        else if constexpr (std::same_as<M, vbool32_t>) return __riscv_vmclr_m_b32(__riscv_vsetvlmax_e32m1());
        else                                           return __riscv_vmclr_m_b64(__riscv_vsetvlmax_e64m1());
    }
    else {
        return rvv_ret<M>(rvv_zero_u8());
    }
}

template <arch::ISA ISA, u32 N, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(riscv_tag, bool v, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        return M{ v ? vl : 0 };
    }
    else if constexpr (rvv_bool_type<M>) {
        if constexpr (sizeof(T) == 1)      return v ? __riscv_vmset_m_b8(vl) : __riscv_vmclr_m_b8(vl);
        else if constexpr (sizeof(T) == 2) return v ? __riscv_vmset_m_b16(vl) : __riscv_vmclr_m_b16(vl);
        else if constexpr (sizeof(T) == 4) return v ? __riscv_vmset_m_b32(vl) : __riscv_vmclr_m_b32(vl);
        else                               return v ? __riscv_vmset_m_b64(vl) : __riscv_vmclr_m_b64(vl);
    }
    else {
        return rvv_ret<M>(__riscv_vmv_v_x_u8m1(v ? 0xFFu : 0x00u, vl * sizeof(T)));
    }
}

template <arch::ISA ISA, u32 N, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M mask_broadcast_(riscv_tag, bool v) noexcept {
    return mask_broadcast_<ISA, N, M, T>(riscv_tag{}, v, rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
