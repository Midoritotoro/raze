#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_REDUCEADD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_REDUCEADD_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        if constexpr (std::is_same_v<reduce_type<T>, f32>) {
            return vaddvq_f32(neon_f32(x));
        }
        else {
            const auto v = neon_f32(x);
            const auto lo = vcvt_f64_f32(vget_low_f32(v));
            const auto hi = vcvt_high_f64_f32(v);
            return static_cast<reduce_type<T>>(vaddvq_f64(vaddq_f64(lo, hi)));
        }
    }
    else if constexpr (std::is_same_v<T, f64>) {
        return vaddvq_f64(neon_f64(x));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_s8(neon_s8(x)));
    }
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_u8(neon_u8(x)));
    }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_s16(neon_s16(x)));
    }
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_u16(neon_u16(x)));
    }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_s32(neon_s32(x)));
    }
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) {
        return static_cast<reduce_type<T>>(vaddlvq_u32(neon_u32(x)));
    }
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) {
        return vaddvq_s64(neon_s64(x));
    }
    else {
        return vaddvq_u64(neon_u64(x));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armneon_tag, V x, M mask) noexcept {
    return reduce_add_<ISA, T>(armneon_tag{}, neon_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(armneon_tag, V x, M mask, V src) noexcept {
    return reduce_add_<ISA, T>(armneon_tag{}, neon_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
