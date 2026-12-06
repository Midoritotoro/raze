#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_LEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_LEFTSHIFT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/bitwise/LeftShift.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if (shift >= bits)
        return sve_ret<V>(svdup_n_u8(0));
    if constexpr (sizeof(T) == 1)      return sve_ret<V>(svlsl_u8_x(svptrue_b8(), sve_u8(x), svdup_n_u8(static_cast<u8>(shift))));
    else if constexpr (sizeof(T) == 2) return sve_ret<V>(svlsl_u16_x(svptrue_b16(), sve_u16(x), svdup_n_u16(static_cast<u16>(shift))));
    else if constexpr (sizeof(T) == 4) return sve_ret<V>(svlsl_n_u32_x(svptrue_b32(), sve_u32(x), shift));
    else                               return sve_ret<V>(svlsl_n_u64_x(svptrue_b64(), sve_u64(x), shift));
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, sve_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (static_cast<u64>(Shift) >= bits) {
        return sve_ret<V>(svdup_n_u8(0));
    }
    else {
        constexpr u64 imm = static_cast<u64>(Shift);
        if constexpr (sizeof(T) == 1)      return sve_ret<V>(svlsl_n_u8_x(svptrue_b8(), sve_u8(x), static_cast<u8>(imm)));
        else if constexpr (sizeof(T) == 2) return sve_ret<V>(svlsl_n_u16_x(svptrue_b16(), sve_u16(x), static_cast<u16>(imm)));
        else if constexpr (sizeof(T) == 4) return sve_ret<V>(svlsl_n_u32_x(svptrue_b32(), sve_u32(x), static_cast<u32>(imm)));
        else                               return sve_ret<V>(svlsl_n_u64_x(svptrue_b64(), sve_u64(x), imm));
    }
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, u32 shift, M mask) noexcept {
    return sve_selectz_raw(left_shift_<ISA, T>(armsve_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, u32 shift, M mask, V src) noexcept {
    return sve_select_raw<T>(left_shift_<ISA, T>(armsve_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return sve_selectz_raw(left_shift_<ISA, T>(armsve_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, sve_intrin_type V, sve_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(armsve_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return sve_select_raw<T>(left_shift_<ISA, T>(armsve_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_BITWISE_LEFTSHIFT_H_
