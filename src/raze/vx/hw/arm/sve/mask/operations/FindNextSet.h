#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDNEXTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDNEXTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FindNextSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_any_mask_type M>
raze_nodiscard raze_always_inline i32 find_next_set_(armsve_tag, M x, u32 shift) noexcept {
    const u32 limit = sve_mask_type<M> ? N : static_cast<u32>(sve_vl_for<M, T>());
    if (shift >= limit) return static_cast<i32>(limit);
    const auto pg = sve_mask_type<M> ? sve_whilelt<T>(0u, N) : sve_vla_ptrue<T>();
    const auto after = (shift == 0) ? sve_to_pred<T>(x) : svbic_b_z(pg, sve_to_pred<T>(x), sve_whilelt_for<M, T>(0ull, static_cast<u64>(shift)));
    return sve_pred_first_true<T>(pg, after);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
