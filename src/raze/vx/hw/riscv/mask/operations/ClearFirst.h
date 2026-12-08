#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARFIRST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, rvv_mask_type M>
raze_nodiscard raze_always_inline M clear_first_(riscv_tag, M x) noexcept {
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    if constexpr (sizeof(T) == 1) {
        const vbool8_t px = rvv_to_pred<T>(x);
        const vbool8_t first_only = __riscv_vmand_mm_b8(px, __riscv_vmsbf_m_b8(px, vl), vl);
        (void)first_only;
        const vbool8_t keep = __riscv_vmandn_mm_b8(px, __riscv_vmsif_m_b8(px, vl), vl);
        return rvv_from_pred<M, T>(keep);
    }
    else if constexpr (sizeof(T) == 2) {
        const vbool16_t px = rvv_to_pred<T>(x);
        return rvv_from_pred<M, T>(__riscv_vmandn_mm_b16(px, __riscv_vmsif_m_b16(px, vl), vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vbool32_t px = rvv_to_pred<T>(x);
        return rvv_from_pred<M, T>(__riscv_vmandn_mm_b32(px, __riscv_vmsif_m_b32(px, vl), vl));
    }
    else {
        const vbool64_t px = rvv_to_pred<T>(x);
        return rvv_from_pred<M, T>(__riscv_vmandn_mm_b64(px, __riscv_vmsif_m_b64(px, vl), vl));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
