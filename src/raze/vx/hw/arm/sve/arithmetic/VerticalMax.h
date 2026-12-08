#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/arithmetic/VerticalMax.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline V vertical_max_(armsve_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)                        return sve_ret<V>(svmaxnm_f32_x(sve_ptrue<u32>(), sve_f32(x), sve_f32(y)));
    else if constexpr (std::is_same_v<T, f64>)                   return sve_ret<V>(svmaxnm_f64_x(sve_ptrue<u64>(), sve_f64(x), sve_f64(y)));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)    return sve_ret<V>(svmax_s8_x(sve_ptrue<u8>(), sve_s8(x), sve_s8(y)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>)  return sve_ret<V>(svmax_u8_x(sve_ptrue<u8>(), sve_u8(x), sve_u8(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)    return sve_ret<V>(svmax_s16_x(sve_ptrue<u16>(), sve_s16(x), sve_s16(y)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>)  return sve_ret<V>(svmax_u16_x(sve_ptrue<u16>(), sve_u16(x), sve_u16(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)    return sve_ret<V>(svmax_s32_x(sve_ptrue<u32>(), sve_s32(x), sve_s32(y)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>)  return sve_ret<V>(svmax_u32_x(sve_ptrue<u32>(), sve_u32(x), sve_u32(y)));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)    return sve_ret<V>(svmax_s64_x(sve_ptrue<u64>(), sve_s64(x), sve_s64(y)));
    else                                                         return sve_ret<V>(svmax_u64_x(sve_ptrue<u64>(), sve_u64(x), sve_u64(y)));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(vertical_max_<ISA, T>(armsve_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(armsve_tag, V x, V y, M mask, V src) noexcept {
    return sve_select_raw<T>(vertical_max_<ISA, T>(armsve_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
