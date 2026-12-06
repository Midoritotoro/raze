#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISZERO_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISZERO_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_zero_(armneon_tag, V x) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) return as<R>(vceqzq_f32(neon_f32(x)));
    else                                  return as<R>(vceqzq_f64(neon_f64(x)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline auto is_zero_(armneon_tag, V x, M mask) noexcept {
    return neon_mask_and(is_zero_<ISA, T>(armneon_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISZERO_H_
