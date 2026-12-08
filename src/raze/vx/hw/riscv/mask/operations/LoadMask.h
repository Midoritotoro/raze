#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, rvv_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(riscv_tag, const bool* mem, Policy = Policy{}) noexcept {
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    const vuint8m1_t raw = __riscv_vle8_v_u8m1(reinterpret_cast<const u8*>(mem), vl);
    if constexpr (sizeof(T) == 1) {
        return rvv_from_pred<M, T>(__riscv_vmsne_vx_u8m1_b8(raw, 0, vl));
    }
    else if constexpr (sizeof(T) == 2) {
        const vuint16m1_t w16 = __riscv_vzext_vf2_u16m1(__riscv_vlmul_trunc_v_u8m1_u8mf2(raw), vl);
        return rvv_from_pred<M, T>(__riscv_vmsne_vx_u16m1_b16(w16, 0, vl));
    }
    else if constexpr (sizeof(T) == 4) {
        const vuint32m1_t w32 = __riscv_vzext_vf4_u32m1(__riscv_vlmul_trunc_v_u8m1_u8mf4(raw), vl);
        return rvv_from_pred<M, T>(__riscv_vmsne_vx_u32m1_b32(w32, 0, vl));
    }
    else {
        const vuint64m1_t w64 = __riscv_vzext_vf8_u64m1(__riscv_vlmul_trunc_v_u8m1_u8mf8(raw), vl);
        return rvv_from_pred<M, T>(__riscv_vmsne_vx_u64m1_b64(w64, 0, vl));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
