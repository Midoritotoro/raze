#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKBITSELECT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKBITSELECT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_any_mask_type M, sve_any_mask_type S, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_bitselect_(armsve_tag, M x, S src, ControlMask mask) noexcept {
    if constexpr (sve_bool_type<M> || sve_bool_type<S> || vla_pred_type<M> || vla_pred_type<S>) {
        const svbool_t pg = sve_vla_ptrue<T>();
        const svbool_t px = sve_to_pred<T>(x);
        const svbool_t ps = sve_to_pred<T>(src);
        const svbool_t pm = sve_to_pred<T>(mask);
        return svorr_b_z(pg, svand_b_z(pg, px, pm), svbic_b_z(pg, ps, pm));
    }
    else {
        return sve_select_raw<T>(x, src, mask);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
