#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_STORE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <neon_intrin_type V>
raze_always_inline void storea_(armneon_tag, void* mem, V x) noexcept {
    vst1q_u8(std::assume_aligned<16>(static_cast<uint8_t*>(mem)), neon_u8(x));
}

template <neon_intrin_type V>
raze_always_inline void storeu_(armneon_tag, void* mem, V x) noexcept {
    vst1q_u8(static_cast<uint8_t*>(mem), neon_u8(x));
}

template <neon_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(armneon_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(armneon_tag{}, mem, x);
    else
        storeu_(armneon_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_STORE_H_
