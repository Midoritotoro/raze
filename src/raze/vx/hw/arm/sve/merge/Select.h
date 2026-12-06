#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MERGE_SELECT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/merge/Select.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V select_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(x, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V select_(armsve_tag, V x, V src, M mask) noexcept {
    return sve_select_raw<T>(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V select_zero_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MERGE_SELECT_H_
