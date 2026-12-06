#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_STORE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <sve_intrin_type V>
raze_always_inline void storeu_(armsve_tag, void* mem, V x) noexcept {
    svst1_u8(svptrue_b8(), static_cast<uint8_t*>(mem), sve_u8(x));
}

template <sve_intrin_type V>
raze_always_inline void storea_(armsve_tag, void* mem, V x) noexcept {
    svst1_u8(svptrue_b8(), std::assume_aligned<16>(static_cast<uint8_t*>(mem)), sve_u8(x));
}

template <sve_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(armsve_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(armsve_tag{}, mem, x);
    else
        storeu_(armsve_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_STORE_H_
