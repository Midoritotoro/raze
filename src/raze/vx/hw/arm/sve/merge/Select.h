#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MERGE_SELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MERGE_SELECT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/merge/Select.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V select_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw<T>(x, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V select_(armsve_tag, V x, V src, M mask) noexcept {
    return sve_select_raw<T>(x, src, mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V select_zero_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw<T>(x, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
