#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARFIRST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_CLEARFIRST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ClearFirst.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, sve_any_mask_type M>
raze_nodiscard raze_always_inline auto clear_first_(armsve_tag, M x) noexcept {
    using R = std::conditional_t<vla_pred_type<M>, svbool_t, M>;
    const auto pg = sve_mask_type<M> ? sve_whilelt<T>(0u, static_cast<u32>(N)) : sve_vla_ptrue<T>();
    const auto p = sve_to_pred<T>(x);
    return sve_from_pred<R, T>(svbic_b_z(pg, p, svbrka_b_z(pg, p)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
