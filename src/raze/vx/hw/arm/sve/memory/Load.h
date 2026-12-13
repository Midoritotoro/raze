#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_LOAD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/Load.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_any_vec_type V>
raze_nodiscard raze_always_inline V loadu_(armsve_tag, const void* mem) noexcept {
    return sve_ret<V>(svld1_u8(sve_ptrue_for<V, u8>(), static_cast<const uint8_t*>(mem)));
}

template <arch::ISA ISA, sve_any_vec_type V>
raze_nodiscard raze_always_inline V loada_(armsve_tag, const void* mem) noexcept {
    return sve_ret<V>(svld1_u8(sve_ptrue_for<V, u8>(), std::assume_aligned<16>(static_cast<const uint8_t*>(mem))));
}

template <arch::ISA ISA, sve_any_vec_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armsve_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>) return loada_<ISA, V>(armsve_tag{}, mem);
    else return loadu_<ISA, V>(armsve_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
