#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKSTORE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/Load.h>
#include <src/raze/vx/hw/arm/neon/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>
#include <src/raze/vx/hw/arm/neon/access/Extract.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/AllOf.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Safe, neon_intrin_type V, neon_mask_type M>
raze_always_inline void mask_storeu_(armneon_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loadu_<ISA, V>(armneon_tag{}, mem);
        storeu_(armneon_tag{}, mem, neon_select_raw(x, cur, mask));
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(armneon_tag{}, mask)) {
            storeu_(armneon_tag{}, mem, x);
            return;
        }
        auto bits = neon_to_bitmask_impl<T>(mask);
        if (!bits)
            return;

        auto* ptr = static_cast<T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            ptr[idx] = extract_<ISA, T>(armneon_tag{}, x, idx);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, neon_intrin_type V, neon_mask_type M>
raze_always_inline void mask_storea_(armneon_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loada_<ISA, V>(armneon_tag{}, mem);
        storea_(armneon_tag{}, mem, neon_select_raw(x, cur, mask));
    }
    else {
        mask_storeu_<ISA, T, Safe>(armneon_tag{}, std::assume_aligned<16>(mem), mask, x);
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, neon_intrin_type V, neon_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(armneon_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        mask_storea_<ISA, T, Safe>(armneon_tag{}, mem, mask, x);
    else
        mask_storeu_<ISA, T, Safe>(armneon_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKSTORE_H_
