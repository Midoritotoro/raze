#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDLASTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_FINDLASTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/FindLastSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_mask_type M>
raze_nodiscard raze_always_inline i32 find_last_set_(armsve_tag, M x) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return find_last_set_<ISA, N, T, Unsafe>(armneon_tag{}, x);
    }
    constexpr u32 total = static_cast<u32>(sizeof(M) / sizeof(T));
    const svbool_t pg = sve_whilelt<T>(0u, N);
    const svbool_t px = svand_b_z(pg, pg, sve_to_pred<T>(x));
    const i32 rev_pos = sve_pred_first_true<T>(sve_ptrue<T>(), sve_rev_pred<T>(px));
    const i32 skipped_tail = static_cast<i32>(total - N);
    const i32 res = rev_pos - skipped_tail;
    return (res > static_cast<i32>(N)) ? static_cast<i32>(N) : res;
}

template <arch::ISA ISA, u32 N, arithmetic_type T, bool Unsafe, sve_mask_type M, sve_mask_type ControlMask>
raze_nodiscard raze_always_inline i32 find_last_set_(armsve_tag, M x, ControlMask mask) noexcept {
    return find_last_set_<ISA, N, T, Unsafe>(armsve_tag{}, mask_and_<ISA, T>(armsve_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
