#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_HORIZONTALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_HORIZONTALMIN_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/reduce/HorizontalMin.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_min_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>)                        return svminnmv_f32(sve_ptrue<u32>(), sve_f32(x));
    else if constexpr (std::is_same_v<T, f64>)                   return svminnmv_f64(sve_ptrue<u64>(), sve_f64(x));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)    return svminv_s8(sve_ptrue<u8>(), sve_s8(x));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>)  return svminv_u8(sve_ptrue<u8>(), sve_u8(x));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)    return svminv_s16(sve_ptrue<u16>(), sve_s16(x));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>)  return svminv_u16(sve_ptrue<u16>(), sve_u16(x));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)    return svminv_s32(sve_ptrue<u32>(), sve_s32(x));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>)  return svminv_u32(sve_ptrue<u32>(), sve_u32(x));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)    return svminv_s64(sve_ptrue<u64>(), sve_s64(x));
    else                                                         return svminv_u64(sve_ptrue<u64>(), sve_u64(x));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(armsve_tag, V x, M mask) noexcept {
    return horizontal_min_<ISA, T>(armsve_tag{}, sve_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(armsve_tag, V x, M mask, V src) noexcept {
    return horizontal_min_<ISA, T>(armsve_tag{}, sve_select_raw<T>(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
