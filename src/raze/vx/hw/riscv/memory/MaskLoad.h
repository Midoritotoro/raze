#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_MASKLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_MASKLOAD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/riscv/memory/Load.h>
#include <src/raze/vx/hw/riscv/memory/MaskzLoad.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstdint>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, bool Safe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(riscv_tag, const void* mem, M mask, V src, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);

        if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vle8_v_u8m1_tu(rvv_u8(src), static_cast<const std::uint8_t*>(mem), mvl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vle16_v_u16m1_tu(rvv_u16(src), static_cast<const std::uint16_t*>(mem), mvl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vle32_v_u32m1_tu(rvv_u32(src), static_cast<const std::uint32_t*>(mem), mvl));
        else return rvv_ret<V>(__riscv_vle64_v_u64m1_tu(rvv_u64(src), static_cast<const std::uint64_t*>(mem), mvl));
    }
    else {
        const auto pred = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1) return rvv_ret<V>(__riscv_vle8_v_u8m1_mu(pred, rvv_u8(src), static_cast<const std::uint8_t*>(mem), vl));
        else if constexpr (sizeof(T) == 2) return rvv_ret<V>(__riscv_vle16_v_u16m1_mu(pred, rvv_u16(src), static_cast<const std::uint16_t*>(mem), vl));
        else if constexpr (sizeof(T) == 4) return rvv_ret<V>(__riscv_vle32_v_u32m1_mu(pred, rvv_u32(src), static_cast<const std::uint32_t*>(mem), vl));
        else return rvv_ret<V>(__riscv_vle64_v_u64m1_mu(pred, rvv_u64(src), static_cast<const std::uint64_t*>(mem), vl));
    }
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, bool Safe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(riscv_tag, const void* mem, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return mask_loadu_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return mask_loadu_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, bool Safe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(riscv_tag, const void* mem, M mask, V src, std::size_t vl) noexcept {
    return mask_loadu_<ISA, V, T, Safe>(riscv_tag{}, std::assume_aligned<16>(mem), mask, src, vl);
}

template <arch::ISA ISA, rvv_any_vec_type V, arithmetic_type T, bool Safe, rvv_any_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(riscv_tag, const void* mem, M mask, V src) noexcept {
    if constexpr (vla_pred_type<M>)
        return mask_loada_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src, static_cast<std::size_t>(mask.vl));
    else
        return mask_loada_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(riscv_tag, const void* mem, M mask, V src, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) return mask_loada_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src);
    else return mask_loadu_<ISA, V, T, Safe>(riscv_tag{}, mem, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
