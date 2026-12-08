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

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_intrin_type V, rvv_mask_type M>
raze_always_inline void mask_storeu_(riscv_tag, void* mem, M mask, V x) noexcept {
    constexpr std::size_t vl = rvv_vl<T>();
    const auto pred = rvv_to_pred<T>(mask);
    if constexpr (sizeof(T) == 1)      __riscv_vse8_v_u8m1_m(pred, static_cast<std::uint8_t*>(mem), rvv_u8(x), vl);
    else if constexpr (sizeof(T) == 2) __riscv_vse16_v_u16m1_m(pred, static_cast<std::uint16_t*>(mem), rvv_u16(x), vl);
    else if constexpr (sizeof(T) == 4) __riscv_vse32_v_u32m1_m(pred, static_cast<std::uint32_t*>(mem), rvv_u32(x), vl);
    else                               __riscv_vse64_v_u64m1_m(pred, static_cast<std::uint64_t*>(mem), rvv_u64(x), vl);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_intrin_type V, rvv_mask_type M>
raze_always_inline void mask_storea_(riscv_tag, void* mem, M mask, V x) noexcept {
    mask_storeu_<ISA, T, Safe>(riscv_tag{}, std::assume_aligned<16>(mem), mask, x);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, rvv_intrin_type V, rvv_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(riscv_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        mask_storea_<ISA, T, Safe>(riscv_tag{}, mem, mask, x);
    else
        mask_storeu_<ISA, T, Safe>(riscv_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
