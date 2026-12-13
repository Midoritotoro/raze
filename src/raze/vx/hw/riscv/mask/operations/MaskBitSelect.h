#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBITSELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKBITSELECT_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type S, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_bitselect_(riscv_tag, M x, S src, ControlMask mask, std::size_t vl) noexcept {
    if constexpr (rvv_bool_type<M> || rvv_bool_type<S> || vla_pred_type<M> || vla_pred_type<S>) {
        const auto px = rvv_to_pred<T>(x, vl);
        const auto ps = rvv_to_pred<T>(src, vl);
        const auto pm = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1)      return __riscv_vmor_mm_b8(__riscv_vmand_mm_b8(px, pm, vl), __riscv_vmandn_mm_b8(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 2) return __riscv_vmor_mm_b16(__riscv_vmand_mm_b16(px, pm, vl), __riscv_vmandn_mm_b16(ps, pm, vl), vl);
        else if constexpr (sizeof(T) == 4) return __riscv_vmor_mm_b32(__riscv_vmand_mm_b32(px, pm, vl), __riscv_vmandn_mm_b32(ps, pm, vl), vl);
        else                               return __riscv_vmor_mm_b64(__riscv_vmand_mm_b64(px, pm, vl), __riscv_vmandn_mm_b64(ps, pm, vl), vl);
    }
    else {
        return rvv_select_raw<T>(x, src, mask, vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, rvv_any_mask_type M, rvv_any_mask_type S, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_bitselect_(riscv_tag, M x, S src, ControlMask mask) noexcept {
    return mask_bitselect_<ISA, T>(riscv_tag{}, x, src, mask, rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
