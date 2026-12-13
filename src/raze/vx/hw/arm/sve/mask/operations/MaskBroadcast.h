#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKBROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKBROADCAST_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_any_mask_type M>
    requires (!vla_pred_type<M>)
raze_nodiscard raze_always_inline M mask_zero_(armsve_tag) noexcept {
    if constexpr (sve_bool_type<M>) {
        return svpfalse_b();
    }
    else {
        return sve_ret<M>(svdup_n_u8(0));
    }
}

template <arch::ISA ISA, u32 N, sve_any_mask_type M, arithmetic_type T>
    requires (!vla_pred_type<M>)
raze_nodiscard raze_always_inline M mask_broadcast_(armsve_tag, bool v) noexcept {
    if constexpr (sve_bool_type<M>) {
        return v ? sve_vla_ptrue<T>() : svpfalse_b();
    }
    else {
        return sve_ret<M>(svdup_n_u8(static_cast<u8>(-static_cast<i8>(v))));
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
