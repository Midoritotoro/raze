#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISUNORDERED_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline neon_mask_vec_t<T> is_unordered_(armneon_tag, V x, V y) noexcept {
    using R = neon_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto ord = vandq_u32(vceqq_f32(neon_f32(x), neon_f32(x)), vceqq_f32(neon_f32(y), neon_f32(y)));
        return as<R>(vmvnq_u32(ord));
    }
    else {
        const auto ord = vandq_u64(vceqq_f64(neon_f64(x), neon_f64(x)), vceqq_f64(neon_f64(y), neon_f64(y)));
        return as<R>(vmvnq_u8(as<uint8x16_t>(ord)));
    }
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline auto is_unordered_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_mask_and(is_unordered_<ISA, T>(armneon_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_COMPARE_ISUNORDERED_H_
