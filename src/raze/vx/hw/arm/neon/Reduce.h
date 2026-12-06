#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/Merge.h>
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
    else if constexpr (std::is_same_v<T, i8>) {
        return static_cast<reduce_type<T>>(vaddlvq_s8(neon_s8(x)));
    }
    else if constexpr (std::is_same_v<T, u8>) {
        return static_cast<reduce_type<T>>(vaddlvq_u8(neon_u8(x)));
    }
    else if constexpr (std::is_same_v<T, i16>) {
        return static_cast<reduce_type<T>>(vaddlvq_s16(neon_s16(x)));
    }
    else if constexpr (std::is_same_v<T, u16>) {
        return static_cast<reduce_type<T>>(vaddlvq_u16(neon_u16(x)));
    }
    else if constexpr (std::is_same_v<T, i32>) {
        return static_cast<reduce_type<T>>(vaddlvq_s32(neon_s32(x)));
    }
    else if constexpr (std::is_same_v<T, u32>) {
        return static_cast<reduce_type<T>>(vaddlvq_u32(neon_u32(x)));
    }
    else if constexpr (std::is_same_v<T, i64>) {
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

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_min_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, i8>)       return vminvq_s8(neon_s8(x));
    else if constexpr (std::is_same_v<T, u8>)  return vminvq_u8(neon_u8(x));
    else if constexpr (std::is_same_v<T, i16>) return vminvq_s16(neon_s16(x));
    else if constexpr (std::is_same_v<T, u16>) return vminvq_u16(neon_u16(x));
    else if constexpr (std::is_same_v<T, i32>) return vminvq_s32(neon_s32(x));
    else if constexpr (std::is_same_v<T, u32>) return vminvq_u32(neon_u32(x));
    else if constexpr (std::is_same_v<T, f32>) return vminnmvq_f32(neon_f32(x));
    else if constexpr (std::is_same_v<T, f64>) {
        const auto v = neon_f64(x);
        return vgetq_lane_f64(vpminnmq_f64(v, v), 0);
    }
    else if constexpr (std::is_same_v<T, i64>) {
        const auto v = neon_s64(x);
        const T a = vgetq_lane_s64(v, 0);
        const T b = vgetq_lane_s64(v, 1);
        return (a < b) ? a : b;
    }
    else {
        const auto v = neon_u64(x);
        const T a = vgetq_lane_u64(v, 0);
        const T b = vgetq_lane_u64(v, 1);
        return (a < b) ? a : b;
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(armneon_tag, V x, M mask) noexcept {
    return horizontal_min_<ISA, T>(armneon_tag{}, neon_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(armneon_tag, V x, M mask, V src) noexcept {
    return horizontal_min_<ISA, T>(armneon_tag{}, neon_select_raw(x, src, mask));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_max_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, i8>)       return vmaxvq_s8(neon_s8(x));
    else if constexpr (std::is_same_v<T, u8>)  return vmaxvq_u8(neon_u8(x));
    else if constexpr (std::is_same_v<T, i16>) return vmaxvq_s16(neon_s16(x));
    else if constexpr (std::is_same_v<T, u16>) return vmaxvq_u16(neon_u16(x));
    else if constexpr (std::is_same_v<T, i32>) return vmaxvq_s32(neon_s32(x));
    else if constexpr (std::is_same_v<T, u32>) return vmaxvq_u32(neon_u32(x));
    else if constexpr (std::is_same_v<T, f32>) return vmaxnmvq_f32(neon_f32(x));
    else if constexpr (std::is_same_v<T, f64>) {
        const auto v = neon_f64(x);
        return vgetq_lane_f64(vpmaxnmq_f64(v, v), 0);
    }
    else if constexpr (std::is_same_v<T, i64>) {
        const auto v = neon_s64(x);
        const T a = vgetq_lane_s64(v, 0);
        const T b = vgetq_lane_s64(v, 1);
        return (a > b) ? a : b;
    }
    else {
        const auto v = neon_u64(x);
        const T a = vgetq_lane_u64(v, 0);
        const T b = vgetq_lane_u64(v, 1);
        return (a > b) ? a : b;
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(armneon_tag, V x, M mask) noexcept {
    return horizontal_max_<ISA, T>(armneon_tag{}, neon_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(armneon_tag, V x, M mask, V src) noexcept {
    return horizontal_max_<ISA, T>(armneon_tag{}, neon_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif