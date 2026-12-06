#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MERGE_SELECT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V select_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(x, mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V select_(armneon_tag, V x, V src, M mask) noexcept {
    return neon_select_raw(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V select_zero_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MERGE_SELECT_H_
