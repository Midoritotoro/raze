#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKNOT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKNOT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M>
raze_nodiscard raze_always_inline auto mask_not_(armsve_tag, M x) noexcept {
    if constexpr (sve_bool_type<M> || vla_pred_type<M>) {
        return svnot_b_z(sve_vla_ptrue<T>(), sve_to_pred<T>(x));
    }
    else {
        return sve_ret<M>(svnot_u8_x(sve_ptrue<u8>(), sve_u8(x)));
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_not_(armsve_tag, M x, ControlMask mask) noexcept {
    return sve_mask_and<T>(mask_not_<ISA, N, T>(armsve_tag{}, x), mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, sve_any_mask_type ControlMask, sve_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_not_(armsve_tag, M x, ControlMask mask, S src) noexcept {
    const auto res = mask_not_<ISA, N, T>(armsve_tag{}, x);
    if constexpr (sve_bool_type<decltype(res)> || sve_bool_type<S> || vla_pred_type<S>) {
        const svbool_t pg = sve_vla_ptrue<T>();
        const svbool_t pr = sve_to_pred<T>(res);
        const svbool_t ps = sve_to_pred<T>(src);
        const svbool_t pm = sve_to_pred<T>(mask);
        return svorr_b_z(pg, svand_b_z(pg, pr, pm), svbic_b_z(pg, ps, pm));
    }
    else {
        return sve_select_raw<T>(res, src, as<M>(mask));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
