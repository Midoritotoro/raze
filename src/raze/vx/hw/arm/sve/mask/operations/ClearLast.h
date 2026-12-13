#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARLAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARLAST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ClearLast.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, sve_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_last_(armsve_tag, M x) noexcept {
    if constexpr (!RAZE_SVE_FIXED_VLEN && sve_mask_type<M>) return clear_last_<ISA, T, N, Unsafe>(armneon_tag{}, x);

    using R = std::conditional_t<vla_pred_type<M>, svbool_t, M>;
    const auto pg_full = sve_ptrue_for<M, T>();
    const auto pg_n = sve_mask_type<M> ? sve_whilelt<T>(0u, static_cast<u32>(N)) : pg_full;

    const auto px = svand_b_z(pg_n, pg_n, sve_to_pred<T>(x));
    const auto rev = sve_rev_pred<T>(px);
    const auto cleared_rev = svbic_b_z(pg_full, rev, svbrka_b_z(pg_full, rev));

    return sve_from_pred<R, T>(svand_b_z(pg_n, pg_n, sve_rev_pred<T>(cleared_rev)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
