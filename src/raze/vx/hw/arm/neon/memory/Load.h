#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_LOAD_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V>
raze_nodiscard raze_always_inline V loada_(armneon_tag, const void* mem) noexcept {
    return as<V>(vld1q_u8(std::assume_aligned<16>(static_cast<const uint8_t*>(mem))));
}

template <arch::ISA ISA, neon_intrin_type V>
raze_nodiscard raze_always_inline V loadu_(armneon_tag, const void* mem) noexcept {
    return as<V>(vld1q_u8(static_cast<const uint8_t*>(mem)));
}

template <arch::ISA ISA, neon_intrin_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armneon_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return loada_<ISA, V>(armneon_tag{}, mem);
    else return loadu_<ISA, V>(armneon_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_LOAD_H_
