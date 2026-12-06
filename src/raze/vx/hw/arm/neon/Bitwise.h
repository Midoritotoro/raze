#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_BITWISE_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_and_(armneon_tag, V x, V y) noexcept {
    return as<V>(vandq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_or_(armneon_tag, V x, V y) noexcept {
    return as<V>(vorrq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_xor_(armneon_tag, V x, V y) noexcept {
    return as<V>(veorq_u8(neon_u8(x), neon_u8(y)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_not_(armneon_tag, V x) noexcept {
    return as<V>(vmvnq_u8(neon_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V bit_andnot_(armneon_tag, V x, V y) noexcept {
    return as<V>(vbicq_u8(neon_u8(y), neon_u8(x)));
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, u32 shift) noexcept {
    if constexpr (sizeof(T) == 1)      return as<V>(vshlq_u8(neon_u8(x), vdupq_n_s8(shift)));
    else if constexpr (sizeof(T) == 2) return as<V>(vshlq_u16(neon_u16(x), vdupq_n_s16(shift)));
    else if constexpr (sizeof(T) == 4) return as<V>(vshlq_u32(neon_u32(x), vdupq_n_s32(shift)));
    else                               return as<V>(vshlq_u64(neon_u64(x), vdupq_n_s64(shift)));
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armneon_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0)
        return x;
    else {
        constexpr i32 imm = static_cast<i32>(Shift);
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_n_u8(neon_u8(x), imm));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_n_u16(neon_u16(x), imm));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_n_u32(neon_u32(x), imm));
        else                               return as<V>(vshlq_n_u64(neon_u64(x), imm));
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_s8(neon_s8(x), vdupq_n_s8(shift)));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_s16(neon_s16(x), vdupq_n_s16(shift)));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_s32(neon_s32(x), vdupq_n_s32(shift)));
        else                               return as<V>(vshlq_s64(neon_s64(x), vdupq_n_s64(shift)));
    }
    else {
        if constexpr (sizeof(T) == 1)      return as<V>(vshlq_u8(neon_u8(x), vdupq_n_s8(shift)));
        else if constexpr (sizeof(T) == 2) return as<V>(vshlq_u16(neon_u16(x), vdupq_n_s16(shift)));
        else if constexpr (sizeof(T) == 4) return as<V>(vshlq_u32(neon_u32(x), vdupq_n_s32(shift)));
        else                               return as<V>(vshlq_u64(neon_u64(x), vdupq_n_s64(shift)));
    }
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, neon_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(armneon_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0)
        return x;
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return as<V>(vshrq_n_s8(neon_s8(x), Shift));
        else if constexpr (sizeof(T) == 2) return as<V>(vshrq_n_s16(neon_s16(x), Shift));
        else if constexpr (sizeof(T) == 4) return as<V>(vshrq_n_s32(neon_s32(x), Shift));
        else                               return as<V>(vshrq_n_s64(neon_s64(x), Shift));
    }
    else {
        if constexpr (static_cast<u32>(Shift) >= bits)
            return as<V>(vdupq_n_u8(0));
        else {
            if constexpr (sizeof(T) == 1)      return as<V>(vshrq_n_u8(neon_u8(x), Shift));
            else if constexpr (sizeof(T) == 2) return as<V>(vshrq_n_u16(neon_u16(x), Shift));
            else if constexpr (sizeof(T) == 4) return as<V>(vshrq_n_u32(neon_u32(x), Shift));
            else                               return as<V>(vshrq_n_u64(neon_u64(x), Shift));
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(armneon_tag, V x, M mask) noexcept {
    return neon_selectz_raw(bit_not_<ISA, T>(armneon_tag{}, x), mask);
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(armneon_tag, V x, M mask, V src) noexcept {
    return neon_select_raw(bit_not_<ISA, T>(armneon_tag{}, x), src, mask);
}

#define RAZE_NEON_BIT_BINARY_MASK(NAME)                                                                      \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask) noexcept {                           \
    return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y), mask);                                        \
}                                                                                                            \
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>                            \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask, V src) noexcept {                    \
    return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y), src, mask);                                    \
}

RAZE_NEON_BIT_BINARY_MASK(bit_and_)
RAZE_NEON_BIT_BINARY_MASK(bit_or_)
RAZE_NEON_BIT_BINARY_MASK(bit_xor_)
RAZE_NEON_BIT_BINARY_MASK(bit_andnot_)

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

#undef RAZE_NEON_BIT_BINARY_MASK

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif