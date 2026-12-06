#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISNOTFINITE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISNOTFINITE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_not_finite_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)
        return as<R>(vcgeq_u32(vshlq_n_u32(neon_u32(x), 1), vdupq_n_u32(0xFF000000u)));
    else
        return as<R>(vcgeq_u64(vshlq_n_u64(neon_u64(x), 1), vdupq_n_u64(0xFFE0000000000000ull)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline auto is_not_finite_(armneon_tag, V x, M mask) noexcept {
    return neon_mask_and(is_not_finite_<ISA, T>(armneon_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISNOTFINITE_H_
