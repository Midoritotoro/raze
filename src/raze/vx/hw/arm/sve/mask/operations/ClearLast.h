#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARLAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARLAST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ClearLast.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, sve_mask_type M>
raze_nodiscard raze_always_inline M clear_last_(armsve_tag, M x) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN) {
        return clear_last_<ISA, T, N, Unsafe>(armneon_tag{}, x);
    }
    const svbool_t pg_full = sve_ptrue<T>();
    const svbool_t pg_n = sve_whilelt<T>(0u, static_cast<u32>(N));
    const svbool_t px = svand_b_z(pg_n, pg_n, sve_to_pred<T>(x));
    const svbool_t rev = sve_rev_pred<T>(px);
    const svbool_t cleared_rev = svbic_b_z(pg_full, rev, svbrka_b_z(pg_full, rev));
    return sve_from_pred<M, T>(svand_b_z(pg_n, pg_n, sve_rev_pred<T>(cleared_rev)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
