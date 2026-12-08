#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(riscv_tag, M x) noexcept {
    if constexpr (N == 0) {
        return true;
    }
    else {
        constexpr std::size_t vl = static_cast<std::size_t>(N);
        if constexpr (sizeof(T) == 1)      return __riscv_vcpop_m_b8(rvv_to_pred<T>(x), vl) == vl;
        else if constexpr (sizeof(T) == 2) return __riscv_vcpop_m_b16(rvv_to_pred<T>(x), vl) == vl;
        else if constexpr (sizeof(T) == 4) return __riscv_vcpop_m_b32(rvv_to_pred<T>(x), vl) == vl;
        else                               return __riscv_vcpop_m_b64(rvv_to_pred<T>(x), vl) == vl;
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_mask_type M, rvv_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(riscv_tag, M x, ControlMask mask) noexcept {
    if constexpr (N == 0) {
        return true;
    }
    else {
        constexpr std::size_t vl = static_cast<std::size_t>(N);
        if constexpr (sizeof(T) == 1) {
            const vbool8_t pm = rvv_to_pred<T>(mask);
            return __riscv_vcpop_m_b8(__riscv_vmand_mm_b8(rvv_to_pred<T>(x), pm, vl), vl) == __riscv_vcpop_m_b8(pm, vl);
        }
        else if constexpr (sizeof(T) == 2) {
            const vbool16_t pm = rvv_to_pred<T>(mask);
            return __riscv_vcpop_m_b16(__riscv_vmand_mm_b16(rvv_to_pred<T>(x), pm, vl), vl) == __riscv_vcpop_m_b16(pm, vl);
        }
        else if constexpr (sizeof(T) == 4) {
            const vbool32_t pm = rvv_to_pred<T>(mask);
            return __riscv_vcpop_m_b32(__riscv_vmand_mm_b32(rvv_to_pred<T>(x), pm, vl), vl) == __riscv_vcpop_m_b32(pm, vl);
        }
        else {
            const vbool64_t pm = rvv_to_pred<T>(mask);
            return __riscv_vcpop_m_b64(__riscv_vmand_mm_b64(rvv_to_pred<T>(x), pm, vl), vl) == __riscv_vcpop_m_b64(pm, vl);
        }
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
