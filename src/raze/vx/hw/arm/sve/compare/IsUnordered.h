#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISUNORDERED_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsUnordered.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_unordered_(armsve_tag, V x, V y) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) p = svcmpuo_f32(sve_ptrue<u32>(), sve_f32(x), sve_f32(y));
    else                                  p = svcmpuo_f64(sve_ptrue<u64>(), sve_f64(x), sve_f64(y));
    return sve_from_pred<sve_mask_vec_t<T>, T>(p);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_unordered_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(is_unordered_<ISA, T>(armsve_tag{}, x, y), as<sve_mask_vec_t<T>>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
