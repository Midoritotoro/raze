#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn) noexcept {
    if constexpr (std::is_same_v<T, f32>)
        return as<V>(vbslq_u32(vdupq_n_u32(0x80000000u), neon_u32(sgn), neon_u32(mag)));
    else
        return as<V>(vbslq_u64(vdupq_n_u64(0x8000000000000000ull), neon_u64(sgn), neon_u64(mag)));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn, M mask) noexcept {
    return neon_selectz_raw(copysign_<ISA, T>(armneon_tag{}, mag, sgn), mask);
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V copysign_(armneon_tag, V mag, V sgn, M mask, V src) noexcept {
    return neon_select_raw(copysign_<ISA, T>(armneon_tag{}, mag, sgn), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_COPYSIGN_H_
