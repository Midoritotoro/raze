#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKZLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKZLOAD_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/memory/Load.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>
#include <src/raze/vx/hw/arm/neon/access/Insert.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/AllOf.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, bool Safe, neon_mask_type M>
raze_nodiscard raze_always_inline V maskz_loadu_(armneon_tag, const void* mem, M mask) noexcept {
    if constexpr (!Safe) {
        return neon_selectz_raw(loadu_<ISA, V>(armneon_tag{}, mem), mask);
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(armneon_tag{}, mask))
            return loadu_<ISA, V>(armneon_tag{}, mem);

        auto bits = neon_to_bitmask_impl<T>(mask);
        if (!bits)
            return as<V>(vdupq_n_u64(0));

        V r = as<V>(vdupq_n_u64(0));
        const auto* ptr = static_cast<const T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            insert_<ISA>(armneon_tag{}, r, idx, ptr[idx]);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
        return r;
    }
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, bool Safe, neon_mask_type M>
raze_nodiscard raze_always_inline V maskz_loada_(armneon_tag, const void* mem, M mask) noexcept {
    if constexpr (!Safe)
        return neon_selectz_raw(loada_<ISA, V>(armneon_tag{}, mem), mask);
    else
        return maskz_loadu_<ISA, V, T, Safe>(armneon_tag{}, std::assume_aligned<16>(mem), mask);
}

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T, bool Safe, neon_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armneon_tag, const void* mem, M mask, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return maskz_loada_<ISA, V, T, Safe>(armneon_tag{}, mem, mask);
    else
        return maskz_loadu_<ISA, V, T, Safe>(armneon_tag{}, mem, mask);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, neon_intrin_type V, neon_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(armneon_tag, const void* mem, M mask, V src, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return mask_loada_<ISA, V, T, Safe>(armneon_tag{}, mem, mask, src);
    else
        return mask_loadu_<ISA, V, T, Safe>(armneon_tag{}, mem, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MEMORY_MASKZLOAD_H_
