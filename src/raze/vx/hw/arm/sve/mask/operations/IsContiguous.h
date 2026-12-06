#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ISCONTIGUOUS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ISCONTIGUOUS_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/IsContiguous.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, sve_mask_type M>
raze_nodiscard raze_always_inline bool is_contiguous_(armsve_tag, M mask, i32 n, i32 k) noexcept {
    if (k <= n) return true;
    const svbool_t pg_n = sve_ptrue<T>();
    const svbool_t pg_range = svbic_b_z(pg_n, sve_whilelt<T>(0u, static_cast<u32>(k)), sve_whilelt<T>(0u, static_cast<u32>(n)));
    return !svptest_any(pg_range, svnot_b_z(pg_range, sve_to_pred<T>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_ISCONTIGUOUS_H_
