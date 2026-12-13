#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(riscv_tag, M x, u32 shift, std::size_t vl) noexcept {
    if (shift >= vl) return static_cast<i32>(vl);

    if constexpr (vla_pred_type<M>) {
        return (shift < x.vl) ? static_cast<i32>(shift) : static_cast<i32>(vl);
    }
    else {
        long idx = -1;

        if constexpr (sizeof(T) == 1) idx = __riscv_vfirst_m_b8(__riscv_vmand_mm_b8(rvv_to_pred<T>(x, vl),
            __riscv_vmsgeu_vx_u16m2_b8(__riscv_vid_v_u16m2(vl), static_cast<std::uint16_t>(shift), vl), vl), vl);
        else if constexpr (sizeof(T) == 2) idx = __riscv_vfirst_m_b16(__riscv_vmand_mm_b16(rvv_to_pred<T>(x, vl),
            __riscv_vmsgeu_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<std::uint16_t>(shift), vl), vl), vl);
        else if constexpr (sizeof(T) == 4) idx = __riscv_vfirst_m_b32(__riscv_vmand_mm_b32(rvv_to_pred<T>(x, vl),
            __riscv_vmsgeu_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), shift, vl), vl), vl);
        else idx = __riscv_vfirst_m_b64(__riscv_vmand_mm_b64(rvv_to_pred<T>(x, vl),
            __riscv_vmsgeu_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<std::uint64_t>(shift), vl), vl), vl);

        return (idx < 0) ? static_cast<i32>(vl) : static_cast<i32>(idx);
    }
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(riscv_tag, M x, u32 shift) noexcept {
    return find_next_set_<ISA, N, T, Unsafe>(riscv_tag{}, x, shift, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
