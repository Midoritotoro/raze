#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_LEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_LEFTSHIFT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    const u32 clamped = (shift >= bits) ? bits : shift;
    if constexpr (sizeof(T) == 1)      return as<V>(vshlq_u8(neon_u8(x), vdupq_n_s8(static_cast<i8>(clamped))));
    else if constexpr (sizeof(T) == 2) return as<V>(vshlq_u16(neon_u16(x), vdupq_n_s16(static_cast<i16>(clamped))));
    else if constexpr (sizeof(T) == 4) return as<V>(vshlq_u32(neon_u32(x), vdupq_n_s32(static_cast<i32>(clamped))));
    else                               return as<V>(vshlq_u64(neon_u64(x), vdupq_n_s64(static_cast<i64>(clamped))));
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (static_cast<u64>(Shift) >= bits) {
        return as<V>(vdupq_n_u8(0));
    }
    else {
        constexpr i32 imm = static_cast<i32>(Shift);
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_n_u8(neon_u8(x), imm));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_n_u16(neon_u16(x), imm));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_n_u32(neon_u32(x), imm));
        else                               return as<V>(vshlq_n_u64(neon_u64(x), imm));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, u32 shift, M mask) noexcept {
    return neon_selectz_raw(left_shift_<ISA, T>(armneon_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, u32 shift, M mask, V src) noexcept {
    return neon_select_raw(left_shift_<ISA, T>(armneon_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return neon_selectz_raw(left_shift_<ISA, T>(armneon_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return neon_select_raw(left_shift_<ISA, T>(armneon_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_LEFTSHIFT_H_
