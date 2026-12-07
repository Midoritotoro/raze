#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FirstN.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, sve_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(armsve_tag, u32 elements) noexcept {
    return sve_from_pred<M, T>(sve_whilelt<T>(0u, elements));
}

template <arch::ISA ISA, u32 N, sve_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(armsve_tag, u64 elements) noexcept {
    return sve_from_pred<M, T>(sve_whilelt<T>(0ull, elements));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif
