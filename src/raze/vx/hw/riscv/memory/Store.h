#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_STORE_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <rvv_intrin_type V>
raze_always_inline void storeu_(riscv_tag, void* mem, V x) noexcept {
    __riscv_vse8_v_u8m1(static_cast<u8*>(mem), rvv_u8(x), rvv_bytes_vl());
}

template <rvv_intrin_type V>
raze_always_inline void storea_(riscv_tag, void* mem, V x) noexcept {
    __riscv_vse8_v_u8m1(std::assume_aligned<16>(static_cast<u8*>(mem)), rvv_u8(x), rvv_bytes_vl());
}

template <rvv_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(riscv_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(riscv_tag{}, mem, x);
    else
        storeu_(riscv_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
