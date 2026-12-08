#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(riscv_tag, M x, u32 shift) noexcept {
    if (shift >= N)
        return static_cast<i32>(N);
    constexpr std::size_t vl = static_cast<std::size_t>(N);
    long idx = -1;
    if constexpr (sizeof(T) == 1) {
        const vbool8_t after = __riscv_vmand_mm_b8(rvv_to_pred<T>(x), __riscv_vmsgeu_vx_u8m1_b8(__riscv_vid_v_u8m1(vl), static_cast<u8>(shift), vl), vl);
        idx = __riscv_vfirst_m_b8(after, vl);
    }
    else if constexpr (sizeof(T) == 2) {
        const vbool16_t after = __riscv_vmand_mm_b16(rvv_to_pred<T>(x), __riscv_vmsgeu_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<u16>(shift), vl), vl);
        idx = __riscv_vfirst_m_b16(after, vl);
    }
    else if constexpr (sizeof(T) == 4) {
        const vbool32_t after = __riscv_vmand_mm_b32(rvv_to_pred<T>(x), __riscv_vmsgeu_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), shift, vl), vl);
        idx = __riscv_vfirst_m_b32(after, vl);
    }
    else {
        const vbool64_t after = __riscv_vmand_mm_b64(rvv_to_pred<T>(x), __riscv_vmsgeu_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<u64>(shift), vl), vl);
        idx = __riscv_vfirst_m_b64(after, vl);
    }
    return (idx < 0) ? static_cast<i32>(N) : static_cast<i32>(idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
