#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/Abs.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline V abs_(armsve_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>)       return x;
    else if constexpr (std::is_same_v<T, f32>) return sve_ret<V>(svabs_f32_x(svptrue_b32(), sve_f32(x)));
    else if constexpr (std::is_same_v<T, f64>) return sve_ret<V>(svabs_f64_x(svptrue_b64(), sve_f64(x)));
    else if constexpr (sizeof(T) == 1)         return sve_ret<V>(svabs_s8_x(svptrue_b8(), sve_s8(x)));
    else if constexpr (sizeof(T) == 2)         return sve_ret<V>(svabs_s16_x(svptrue_b16(), sve_s16(x)));
    else if constexpr (sizeof(T) == 4)         return sve_ret<V>(svabs_s32_x(svptrue_b32(), sve_s32(x)));
    else                                       return sve_ret<V>(svabs_s64_x(svptrue_b64(), sve_s64(x)));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V abs_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw(abs_<ISA, T>(armsve_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V abs_(armsve_tag, V x, M mask, V src) noexcept {
    return sve_select_raw<T>(abs_<ISA, T>(armsve_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_ABS_H_
