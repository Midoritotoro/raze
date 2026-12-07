#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V vertical_max_(armneon_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)                        return as<V>(vmaxnmq_f32(neon_f32(x), neon_f32(y)));
    else if constexpr (std::is_same_v<T, f64>)                   return as<V>(vmaxnmq_f64(neon_f64(x), neon_f64(y)));
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>)    return as<V>(vmaxq_s8(neon_s8(x), neon_s8(y)));
    else if constexpr (sizeof(T) == 1 && std::is_unsigned_v<T>)  return as<V>(vmaxq_u8(neon_u8(x), neon_u8(y)));
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>)    return as<V>(vmaxq_s16(neon_s16(x), neon_s16(y)));
    else if constexpr (sizeof(T) == 2 && std::is_unsigned_v<T>)  return as<V>(vmaxq_u16(neon_u16(x), neon_u16(y)));
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>)    return as<V>(vmaxq_s32(neon_s32(x), neon_s32(y)));
    else if constexpr (sizeof(T) == 4 && std::is_unsigned_v<T>)  return as<V>(vmaxq_u32(neon_u32(x), neon_u32(y)));
    else if constexpr (sizeof(T) == 8 && std::is_signed_v<T>) {
        const auto m = vcgtq_s64(neon_s64(x), neon_s64(y));
        return as<V>(vbslq_s64(m, neon_s64(x), neon_s64(y)));
    }
    else {
        const auto m = vcgtq_u64(neon_u64(x), neon_u64(y));
        return as<V>(vbslq_u64(m, neon_u64(x), neon_u64(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(armneon_tag, V x, V y, M mask) noexcept {
    return neon_selectz_raw(vertical_max_<ISA, T>(armneon_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(armneon_tag, V x, V y, M mask, V src) noexcept {
    return neon_select_raw(vertical_max_<ISA, T>(armneon_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif
