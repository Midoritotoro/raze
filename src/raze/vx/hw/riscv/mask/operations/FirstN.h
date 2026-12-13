#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(riscv_tag, u64 elements, std::size_t vl) noexcept {
    const u64 clamped = (elements > vl) ? vl : elements;

    if constexpr (vla_pred_type<M>) {
        return M{ static_cast<std::size_t>(clamped) };
    }
    else {
        if constexpr (sizeof(T) == 1) {
            if (clamped >= vl) return rvv_from_pred<M, T>(__riscv_vmset_m_b8(vl), vl);
            return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u16m2_b8(__riscv_vid_v_u16m2(vl), static_cast<std::uint16_t>(clamped), vl), vl);
        }
        else if constexpr (sizeof(T) == 2) return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<std::uint16_t>(clamped), vl), vl);
        else if constexpr (sizeof(T) == 4) return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), static_cast<std::uint32_t>(clamped), vl), vl);
        else return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<std::uint64_t>(clamped), vl), vl);
    }
}

template <arch::ISA ISA, u32 N, rvv_any_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(riscv_tag, u64 elements) noexcept {
    if constexpr (rvv_mask_type<M>) {
        const u64 clamped = (elements > N) ? N : elements;
        return first_n_<ISA, N, M, T>(riscv_tag{}, clamped, rvv_vl<T>());
    }
    else {
        return first_n_<ISA, N, M, T>(riscv_tag{}, elements, rvv_vl_for<M, T>());
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
