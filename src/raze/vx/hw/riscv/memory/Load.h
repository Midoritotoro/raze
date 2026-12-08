#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MEMORY_LOAD_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, rvv_intrin_type V>
raze_nodiscard raze_always_inline V loadu_(riscv_tag, const void* mem) noexcept {
    return rvv_ret<V>(__riscv_vle8_v_u8m1(static_cast<const u8*>(mem), rvv_bytes_vl()));
}

template <arch::ISA ISA, rvv_intrin_type V>
raze_nodiscard raze_always_inline V loada_(riscv_tag, const void* mem) noexcept {
    return rvv_ret<V>(__riscv_vle8_v_u8m1(std::assume_aligned<16>(static_cast<const u8*>(mem)), rvv_bytes_vl()));
}

template <arch::ISA ISA, rvv_intrin_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(riscv_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return loada_<ISA, V>(riscv_tag{}, mem);
    else
        return loadu_<ISA, V>(riscv_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
