#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ISCONTIGUOUS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_ISCONTIGUOUS_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/ToBitmask.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, rvv_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(riscv_tag, M mask, i32 n, i32 k) noexcept {
    if (k <= n)
        return true;
    if constexpr ((sizeof(M) / sizeof(T)) <= 64) {
        const u64 bits = rvv_to_bitmask_impl<T>(mask);
        const u32 len = static_cast<u32>(k - n);
        const u64 window = (len >= 64) ? ~u64(0) : ((u64(1) << len) - 1ull);
        return ((bits >> static_cast<u32>(n)) & window) == window;
    }
    else {
        constexpr std::size_t vl = static_cast<std::size_t>(N);
        const vuint8m1_t ids = __riscv_vid_v_u8m1(vl);
        const vbool8_t in_win = __riscv_vmand_mm_b8(
            __riscv_vmsgeu_vx_u8m1_b8(ids, static_cast<u8>(n), vl),
            __riscv_vmsltu_vx_u8m1_b8(ids, static_cast<u8>(k), vl), vl);
        const vbool8_t active = __riscv_vmand_mm_b8(rvv_to_pred<T>(mask), in_win, vl);
        return __riscv_vcpop_m_b8(active, vl) == static_cast<std::size_t>(k - n);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
