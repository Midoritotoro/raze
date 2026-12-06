#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARFIRST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ClearFirst.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, sve_mask_type M>
raze_nodiscard raze_always_inline M clear_first_(armsve_tag, M x) noexcept {
    const svbool_t pg = sve_whilelt<T>(0u, static_cast<u32>(N));
    const svbool_t p = sve_to_pred<T>(x);
    const svbool_t upto_first = svbrka_b_z(pg, p);
    return sve_from_pred<M, T>(svbic_b_z(pg, p, upto_first));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARFIRST_H_
