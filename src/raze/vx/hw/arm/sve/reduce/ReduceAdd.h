#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_REDUCEADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_REDUCE_REDUCEADD_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/reduce/ReduceAdd.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armsve_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (std::is_same_v<reduce_type<T>, f32>) {
            return svaddv_f32(sve_ptrue<u32>(), sve_f32(x));
        }
        else {
            if constexpr (!RAZE_SVE_FIXED_VLEN) {
                return reduce_add_<ISA, T>(armneon_tag{}, x);
            }
            const svfloat32_t fx = sve_f32(x);
            const svfloat64_t even = svcvt_f64_f32_x(sve_ptrue<u64>(), fx);
            const svfloat64_t odd  = svcvt_f64_f32_x(sve_ptrue<u64>(), svext_f32(fx, fx, 1));
            return static_cast<reduce_type<T>>(svaddv_f64(sve_ptrue<u64>(), svadd_f64_x(sve_ptrue<u64>(), even, odd)));
        }
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return svaddv_f64(sve_ptrue<u64>(), sve_f64(x));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)   return static_cast<reduce_type<T>>(svaddv_s8(sve_ptrue<u8>(), sve_s8(x)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return static_cast<reduce_type<T>>(svaddv_u8(sve_ptrue<u8>(), sve_u8(x)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)   return static_cast<reduce_type<T>>(svaddv_s16(sve_ptrue<u16>(), sve_s16(x)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return static_cast<reduce_type<T>>(svaddv_u16(sve_ptrue<u16>(), sve_u16(x)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)   return static_cast<reduce_type<T>>(svaddv_s32(sve_ptrue<u32>(), sve_s32(x)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return static_cast<reduce_type<T>>(svaddv_u32(sve_ptrue<u32>(), sve_u32(x)));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>)   return static_cast<reduce_type<T>>(svaddv_s64(sve_ptrue<u64>(), sve_s64(x)));
    else                                                        return static_cast<reduce_type<T>>(svaddv_u64(sve_ptrue<u64>(), sve_u64(x)));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armsve_tag, V x, M mask) noexcept {
    return reduce_add_<ISA, T>(armsve_tag{}, sve_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armsve_tag, V x, M mask, V src) noexcept {
    return reduce_add_<ISA, T>(armsve_tag{}, sve_select_raw<T>(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
