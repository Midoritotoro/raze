#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_COUNTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_COUNTSET_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/CountSet.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M>
raze_nodiscard raze_always_inline sizetype count_set_(armsve_tag, M x) noexcept {
    if constexpr (sve_mask_type<M> && (N == 0)) return 0;
    const svbool_t pg = sve_mask_type<M> ? sve_whilelt<T>(0u, static_cast<u32>(N)) : sve_vla_ptrue<T>();
    const svbool_t p = sve_to_pred<T>(x);
    if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(svcntp_b8(pg, p));
    else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(svcntp_b16(pg, p));
    else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(svcntp_b32(pg, p));
    else                               return static_cast<sizetype>(svcntp_b64(pg, p));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline sizetype count_set_(armsve_tag, M x, ControlMask mask) noexcept {
    if constexpr (sve_mask_type<M> && (N == 0)) return 0;
    const svbool_t pg = sve_mask_type<M> ? sve_whilelt<T>(0u, static_cast<u32>(N)) : sve_vla_ptrue<T>();
    const svbool_t p = svand_b_z(pg, sve_to_pred<T>(x), sve_to_pred<T>(mask));
    if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(svcntp_b8(pg, p));
    else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(svcntp_b16(pg, p));
    else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(svcntp_b32(pg, p));
    else                               return static_cast<sizetype>(svcntp_b64(pg, p));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
