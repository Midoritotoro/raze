#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V abs_(armneon_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>)       return x;
    else if constexpr (std::is_same_v<T, f32>) return as<V>(vabsq_f32(neon_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vabsq_f64(neon_f64(x)));
    else if constexpr (sizeof(T) == 1)         return as<V>(vabsq_s8(neon_s8(x)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vabsq_s16(neon_s16(x)));
    else if constexpr (sizeof(T) == 4)         return as<V>(vabsq_s32(neon_s32(x)));
    else                                       return as<V>(vabsq_s64(neon_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V abs_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(abs_<ISA, T>(armneon_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V abs_(armneon_tag, V x, M mask, V src) noexcept {
    return neon_select_raw(abs_<ISA, T>(armneon_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_ABS_H_
