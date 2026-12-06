#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_NOTEQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_NOTEQUAL_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/arm/neon/compare/Equal.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> not_equal_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    return as<R>(vmvnq_u8(neon_u8(equal_<ISA, T>(armneon_tag{}, x, y))));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline auto not_equal_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_mask_and(not_equal_<ISA, T>(armneon_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_NOTEQUAL_H_
