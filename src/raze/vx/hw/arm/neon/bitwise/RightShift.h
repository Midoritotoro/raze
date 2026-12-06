#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_RIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_RIGHTSHIFT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    const i32 s = -static_cast<i32>((shift >= bits) ? bits : shift);
    if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_s8(neon_s8(x), vdupq_n_s8(static_cast<i8>(s))));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_s16(neon_s16(x), vdupq_n_s16(static_cast<i16>(s))));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_s32(neon_s32(x), vdupq_n_s32(static_cast<i32>(s))));
        else                               return as<V>(vshlq_s64(neon_s64(x), vdupq_n_s64(static_cast<i64>(s))));
    }
    else {
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_u8(neon_u8(x), vdupq_n_s8(static_cast<i8>(s))));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_u16(neon_u16(x), vdupq_n_s16(static_cast<i16>(s))));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_u32(neon_u32(x), vdupq_n_s32(static_cast<i32>(s))));
        else                               return as<V>(vshlq_u64(neon_u64(x), vdupq_n_s64(static_cast<i64>(s))));
    }
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (std::is_signed_v<T>) {
        constexpr i32 imm = static_cast<i32>((static_cast<u64>(Shift) >= bits) ? bits : static_cast<u64>(Shift));
        if constexpr (sizeof(T) == 1)      return as<V>(vshrq_n_s8(neon_s8(x), imm));
        else if constexpr (sizeof(T) == 2) return as<V>(vshrq_n_s16(neon_s16(x), imm));
        else if constexpr (sizeof(T) == 4) return as<V>(vshrq_n_s32(neon_s32(x), imm));
        else                               return as<V>(vshrq_n_s64(neon_s64(x), imm));
    }
    else {
        if constexpr (static_cast<u64>(Shift) >= bits) {
            return as<V>(vdupq_n_u8(0));
        }
        else {
            constexpr i32 imm = static_cast<i32>(Shift);
            if constexpr (sizeof(T) == 1)      return as<V>(vshrq_n_u8(neon_u8(x), imm));
            else if constexpr (sizeof(T) == 2) return as<V>(vshrq_n_u16(neon_u16(x), imm));
            else if constexpr (sizeof(T) == 4) return as<V>(vshrq_n_u32(neon_u32(x), imm));
            else                               return as<V>(vshrq_n_u64(neon_u64(x), imm));
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, u32 shift, M mask) noexcept {
    return neon_selectz_raw(right_shift_<ISA, T>(armneon_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, u32 shift, M mask, V src) noexcept {
    return neon_select_raw(right_shift_<ISA, T>(armneon_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return neon_selectz_raw(right_shift_<ISA, T>(armneon_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return neon_select_raw(right_shift_<ISA, T>(armneon_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_RIGHTSHIFT_H_
