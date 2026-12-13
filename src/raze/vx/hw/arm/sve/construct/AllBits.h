#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_CONSTRUCT_ALLBITS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_CONSTRUCT_ALLBITS_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/construct/AllBits.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sve_any_vec_type V, arithmetic_type T = u8>
raze_nodiscard raze_always_inline V all_bits_(armsve_tag) noexcept {
    return sve_ret<V>(svdup_n_u8(0xFFu));
}

template <arch::ISA ISA, sve_any_vec_type V, arithmetic_type T, sve_any_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(armsve_tag, M mask) noexcept {
    return sve_selectz_raw<T>(all_bits_<ISA, V, T>(armsve_tag{}), mask);
}

template <arch::ISA ISA, sve_any_vec_type V, arithmetic_type T, sve_any_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(armsve_tag, M mask, V src) noexcept {
    return sve_select_raw<T>(all_bits_<ISA, V, T>(armsve_tag{}), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
