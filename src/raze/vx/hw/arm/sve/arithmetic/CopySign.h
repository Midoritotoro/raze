#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/CopySign.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V copysign_(armsve_tag, V mag, V sgn) noexcept {
#if __RAZE_CUR_HAS_SVE2
    if constexpr (has_sve2<ISA>) {
        if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svbsl_u32(sve_u32(sgn), sve_u32(mag), svdup_n_u32(0x80000000u)));
        else return sve_ret<V>(svbsl_u64(sve_u64(sgn), sve_u64(mag), svdup_n_u64(0x8000000000000000ull)));
    }
#endif
    if constexpr (std::is_same_v<T, f32>) {
        const auto sgn_mask = svdup_n_u32(0x80000000u);
        return sve_ret<V>(svorr_u32_x(sve_ptrue_for<V, u32>(),
            svbic_u32_x(sve_ptrue_for<V, u32>(), sve_u32(mag), sgn_mask),
            svand_u32_x(sve_ptrue_for<V, u32>(), sve_u32(sgn), sgn_mask)));
    }
    else {
        const auto sgn_mask = svdup_n_u64(0x8000000000000000ull);
        return sve_ret<V>(svorr_u64_x(sve_ptrue_for<V, u64>(),
            svbic_u64_x(sve_ptrue_for<V, u64>(), sve_u64(mag), sgn_mask),
            svand_u64_x(sve_ptrue_for<V, u64>(), sve_u64(sgn), sgn_mask)));
    }
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armsve_tag, V mag, V sgn, M mask) noexcept {
    return sve_selectz_raw<T>(copysign_<ISA, T>(armsve_tag{}, mag, sgn), mask);
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armsve_tag, V mag, V sgn, M mask, V src) noexcept {
    return sve_select_raw<T>(copysign_<ISA, T>(armsve_tag{}, mag, sgn), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
