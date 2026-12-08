#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/compare/GreaterEqual.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> greater_equal_(armsve_tag, V x, V y) noexcept {
    svbool_t p{};
    if constexpr (std::is_same_v<T, f32>)                        p = svcmpge_f32(sve_ptrue<u32>(), sve_f32(x), sve_f32(y));
    else if constexpr (std::is_same_v<T, f64>)                   p = svcmpge_f64(sve_ptrue<u64>(), sve_f64(x), sve_f64(y));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)    p = svcmpge_s8(sve_ptrue<u8>(), sve_s8(x), sve_s8(y));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>)  p = svcmpge_u8(sve_ptrue<u8>(), sve_u8(x), sve_u8(y));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)    p = svcmpge_s16(sve_ptrue<u16>(), sve_s16(x), sve_s16(y));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>)  p = svcmpge_u16(sve_ptrue<u16>(), sve_u16(x), sve_u16(y));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)    p = svcmpge_s32(sve_ptrue<u32>(), sve_s32(x), sve_s32(y));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>)  p = svcmpge_u32(sve_ptrue<u32>(), sve_u32(x), sve_u32(y));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)    p = svcmpge_s64(sve_ptrue<u64>(), sve_s64(x), sve_s64(y));
    else                                                         p = svcmpge_u64(sve_ptrue<u64>(), sve_u64(x), sve_u64(y));
    return sve_from_pred<sve_mask_vec_t<T>, T>(p);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline sve_mask_vec_t<T> greater_equal_(armsve_tag, V x, V y, M mask) noexcept {
    return sve_selectz_raw(greater_equal_<ISA, T>(armsve_tag{}, x, y), as<sve_mask_vec_t<T>>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
