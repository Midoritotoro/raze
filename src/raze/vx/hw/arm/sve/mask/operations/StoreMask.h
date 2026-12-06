#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/StoreMask.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, sve_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(armsve_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    auto* p = reinterpret_cast<uint8_t*>(mem);
    const svbool_t pg = sve_whilelt<T>(0u, N);
    const svbool_t active = svand_b_z(pg, pg, sve_to_pred<T>(mask));
    if constexpr (sizeof(T) == 1)      svst1_u8(pg, p, svdup_n_u8_z(active, 1u));
    else if constexpr (sizeof(T) == 2) svst1b_u16(pg, p, svdup_n_u16_z(active, 1u));
    else if constexpr (sizeof(T) == 4) svst1b_u32(pg, p, svdup_n_u32_z(active, 1u));
    else                               svst1b_u64(pg, p, svdup_n_u64_z(active, 1u));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_STOREMASK_H_
