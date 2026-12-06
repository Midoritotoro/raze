#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FindNextSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(armsve_tag, M x, u32 shift) noexcept {
    if (shift >= N) return static_cast<i32>(N);
    const svbool_t pg = sve_whilelt<T>(0u, N);
    const svbool_t after = (shift == 0) ? sve_to_pred<T>(x) : svbic_b_z(pg, sve_to_pred<T>(x), sve_whilelt<T>(0u, shift));
    return sve_pred_first_true<T>(pg, after);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDNEXTSET_H_
