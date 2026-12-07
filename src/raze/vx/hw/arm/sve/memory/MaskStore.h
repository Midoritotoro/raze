#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MEMORY_MASKSTORE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/MaskStore.h>
#include <src/raze/vx/hw/arm/sve/memory/Load.h>
#include <src/raze/vx/hw/arm/sve/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Safe, sve_intrin_type V, sve_mask_type M>
raze_always_inline void mask_storeu_(armsve_tag, void* mem, M mask, V x) noexcept {
    const svbool_t pg = sve_to_pred<T>(mask);
    if constexpr (std::is_same_v<T, f32>)      svst1_f32(pg, static_cast<float*>(mem), sve_f32(x));
    else if constexpr (std::is_same_v<T, f64>) svst1_f64(pg, static_cast<double*>(mem), sve_f64(x));
    else if constexpr (sizeof(T) == 1)         svst1_u8(pg, static_cast<uint8_t*>(mem), sve_u8(x));
    else if constexpr (sizeof(T) == 2)         svst1_u16(pg, static_cast<uint16_t*>(mem), sve_u16(x));
    else if constexpr (sizeof(T) == 4)         svst1_u32(pg, static_cast<uint32_t*>(mem), sve_u32(x));
    else                                       svst1_u64(pg, static_cast<uint64_t*>(mem), sve_u64(x));
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, sve_intrin_type V, sve_mask_type M>
raze_always_inline void mask_storea_(armsve_tag, void* mem, M mask, V x) noexcept {
    mask_storeu_<ISA, T, Safe>(armsve_tag{}, std::assume_aligned<16>(mem), mask, x);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, sve_intrin_type V, sve_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(armsve_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        mask_storea_<ISA, T, Safe>(armsve_tag{}, mem, mask, x);
    else
        mask_storeu_<ISA, T, Safe>(armsve_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif
