#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, rvv_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(riscv_tag, u64 elements) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    const u64 clamped = (elements > N) ? N : elements;
    if constexpr (sizeof(T) == 1)      return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u8m1_b8(__riscv_vid_v_u8m1(vl), static_cast<u8>(clamped), vl));
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<u16>(clamped), vl));
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), static_cast<u32>(clamped), vl));
    else                               return rvv_from_pred<M, T>(__riscv_vmsltu_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), clamped, vl));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
