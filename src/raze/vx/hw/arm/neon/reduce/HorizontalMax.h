#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_HORIZONTALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_HORIZONTALMAX_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_max_(armneon_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return vmaxnmvq_f32(neon_f32(x));
    else if constexpr (std::is_same_v<T, f64>) {
        const auto v = neon_f64(x);
        return vgetq_lane_f64(vpmaxnmq_f64(v, v), 0);
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)   return vmaxvq_s8(neon_s8(x));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>) return vmaxvq_u8(neon_u8(x));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)   return vmaxvq_s16(neon_s16(x));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>) return vmaxvq_u16(neon_u16(x));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)   return vmaxvq_s32(neon_s32(x));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>) return vmaxvq_u32(neon_u32(x));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) {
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
