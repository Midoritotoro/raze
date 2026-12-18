#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_MASKSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_MASKSTORE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/riscv/memory/Load.h>
#include <src/raze/vx/hw/riscv/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstdint>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void mask_storeu_(riscv_tag, void* mem, M mask, V x, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        (void)vl;
        const std::size_t mvl = static_cast<std::size_t>(mask.vl);

        if constexpr (sizeof(T) == 1)      __riscv_vse8(static_cast<std::uint8_t*>(mem), rvv_u8(x), mvl);
        else if constexpr (sizeof(T) == 2) __riscv_vse16(static_cast<std::uint16_t*>(mem), rvv_u16(x), mvl);
        else if constexpr (sizeof(T) == 4) __riscv_vse32(static_cast<std::uint32_t*>(mem), rvv_u32(x), mvl);
        else                               __riscv_vse64(static_cast<std::uint64_t*>(mem), rvv_u64(x), mvl);
    }
    else {
        const auto pred = rvv_to_pred<T>(mask, vl);

        if constexpr (sizeof(T) == 1)      __riscv_vse8(pred, static_cast<std::uint8_t*>(mem), rvv_u8(x), vl);
        else if constexpr (sizeof(T) == 2) __riscv_vse16(pred, static_cast<std::uint16_t*>(mem), rvv_u16(x), vl);
        else if constexpr (sizeof(T) == 4) __riscv_vse32(pred, static_cast<std::uint32_t*>(mem), rvv_u32(x), vl);
        else                               __riscv_vse64(pred, static_cast<std::uint64_t*>(mem), rvv_u64(x), vl);
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void mask_storeu_(riscv_tag, void* mem, M mask, V x) noexcept {
    if constexpr (vla_pred_type<M>)
        mask_storeu_<ISA, T, Safe>(riscv_tag{}, mem, mask, x, static_cast<std::size_t>(mask.vl));
    else
        mask_storeu_<ISA, T, Safe>(riscv_tag{}, mem, mask, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void mask_storea_(riscv_tag, void* mem, M mask, V x, std::size_t vl) noexcept {
    mask_storeu_<ISA, T, Safe>(riscv_tag{}, std::assume_aligned<16>(mem), mask, x, vl);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M>
raze_always_inline void mask_storea_(riscv_tag, void* mem, M mask, V x) noexcept {
    if constexpr (vla_pred_type<M>)
        mask_storea_<ISA, T, Safe>(riscv_tag{}, mem, mask, x, static_cast<std::size_t>(mask.vl));
    else
        mask_storea_<ISA, T, Safe>(riscv_tag{}, mem, mask, x, rvv_vl_for<V, T>());
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_any_vec_type V, rvv_any_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(riscv_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) mask_storea_<ISA, T, Safe>(riscv_tag{}, mem, mask, x);
    else mask_storeu_<ISA, T, Safe>(riscv_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
