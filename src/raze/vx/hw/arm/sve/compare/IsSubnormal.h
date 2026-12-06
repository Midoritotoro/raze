#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISSUBNORMAL_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/IsSubnormal.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_subnormal_(armsve_tag, V x) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>) {
        const auto shifted = svlsl_n_u32_x(svptrue_b32(), sve_u32(x), 1);
        const svbool_t nz = svcmpne_n_u32(svptrue_b32(), shifted, 0u);
        p = svcmplt_n_u32(nz, shifted, 0x01000000u);
    }
    else {
        const auto shifted = svlsl_n_u64_x(svptrue_b64(), sve_u64(x), 1);
        const svbool_t nz = svcmpne_n_u64(svptrue_b64(), shifted, 0ull);
        p = svcmplt_n_u64(nz, shifted, 0x0020000000000000ull);
    }
    return sve_from_pred<sve_mask_vec_t<T>, T>(p);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> is_subnormal_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(is_subnormal_<ISA, T>(armsve_tag{}, x), as<sve_mask_vec_t<T>>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_ISSUBNORMAL_H_
