#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARLAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_CLEARLAST_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/FindLastSet.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_last_(riscv_tag, M x, std::size_t vl) noexcept {
    using R = std::conditional_t<vla_pred_type<M>, rvv_pred_t<T>, M>;
    const i32 lead = find_last_set_<ISA, static_cast<u32>(N), T, Unsafe>(riscv_tag{}, x, vl);
    if constexpr (!Unsafe) { if (lead >= static_cast<i32>(vl) || lead < 0) return rvv_from_pred<R, T>(rvv_to_pred<T>(x, vl), vl); }

    const u32 pos = (static_cast<u32>(vl) - 1u) - static_cast<u32>(lead);

    if constexpr (sizeof(T) == 1) return rvv_from_pred<R, T>(__riscv_vmandn_mm_b8(rvv_to_pred<T>(x, vl), __riscv_vmseq_vx_u16m2_b8(__riscv_vid_v_u16m2(vl), static_cast<std::uint16_t>(pos), vl), vl), vl);
    else if constexpr (sizeof(T) == 2) return rvv_from_pred<R, T>(__riscv_vmandn_mm_b16(rvv_to_pred<T>(x, vl), __riscv_vmseq_vx_u16m1_b16(__riscv_vid_v_u16m1(vl), static_cast<std::uint16_t>(pos), vl), vl), vl);
    else if constexpr (sizeof(T) == 4) return rvv_from_pred<R, T>(__riscv_vmandn_mm_b32(rvv_to_pred<T>(x, vl), __riscv_vmseq_vx_u32m1_b32(__riscv_vid_v_u32m1(vl), pos, vl), vl), vl);
    else return rvv_from_pred<R, T>(__riscv_vmandn_mm_b64(rvv_to_pred<T>(x, vl), __riscv_vmseq_vx_u64m1_b64(__riscv_vid_v_u64m1(vl), static_cast<std::uint64_t>(pos), vl), vl), vl);
}

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_last_(riscv_tag, M x) noexcept {
    return clear_last_<ISA, T, N, Unsafe>(riscv_tag{}, x, rvv_mask_type<M> ? static_cast<std::size_t>(N) : rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
