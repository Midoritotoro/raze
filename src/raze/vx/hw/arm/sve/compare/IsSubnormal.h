#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISSUBNORMAL_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsSubnormal.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_subnormal_(armsve_tag, V x) noexcept {
    svbool_t p{};

    if constexpr (std::is_same_v<T, f32>) {
        const svbool_t pg = sve_ptrue_for<V, u32>();
        const auto shifted = svlsl_n_u32_x(pg, sve_u32(x), 1);
        p = svcmplt_n_u32(svcmpne_n_u32(pg, shifted, 0u), shifted, 0x01000000u);
    }
    else {
        const svbool_t pg = sve_ptrue_for<V, u64>();
        const auto shifted = svlsl_n_u64_x(pg, sve_u64(x), 1);
        p = svcmplt_n_u64(svcmpne_n_u64(pg, shifted, 0ull), shifted, 0x0020000000000000ull);
    }

    return sve_from_pred<sve_mask_return_t<V, T>, T>(p);
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline sve_mask_return_t<V, T> is_subnormal_(armsve_tag, V x, M mask) noexcept {
    return sve_mask_and<T>(is_subnormal_<ISA, T>(armsve_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
