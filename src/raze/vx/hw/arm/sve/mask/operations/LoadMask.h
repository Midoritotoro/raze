#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/LoadMask.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, sve_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(armsve_tag, const bool* mem, Policy = Policy{}) noexcept {
    const auto* p = reinterpret_cast<const uint8_t*>(mem);
    const svbool_t pg = sve_whilelt<T>(0u, N);
    svbool_t res{};
    if constexpr (sizeof(T) == 1)      res = svcmpne_n_u8(pg, svld1_u8(pg, p), 0);
    else if constexpr (sizeof(T) == 2) res = svcmpne_n_u16(pg, svld1ub_u16(pg, p), 0);
    else if constexpr (sizeof(T) == 4) res = svcmpne_n_u32(pg, svld1ub_u32(pg, p), 0);
    else                               res = svcmpne_n_u64(pg, svld1ub_u64(pg, p), 0);
    return sve_from_pred<M, T>(res);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_LOADMASK_H_
