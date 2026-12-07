#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_LEFTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_LEFTSHIFT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if (shift >= bits)
        return as<V>(ppc_zero_u8());
    if constexpr (sizeof(T) == 1)      return as<V>(vec_sl(ppc_u8(x), vec_splats(static_cast<u8>(shift))));
    else if constexpr (sizeof(T) == 2) return as<V>(vec_sl(ppc_u16(x), vec_splats(static_cast<u16>(shift))));
    else if constexpr (sizeof(T) == 4) return as<V>(vec_sl(ppc_u32(x), vec_splats(static_cast<u32>(shift))));
    else {
#if RAZE_HAS_VSX_SUPPORT
        if constexpr (has_vsx_p8<ISA>)
            return as<V>(vec_sl(ppc_u64(x), vec_splats(static_cast<unsigned long long>(shift))));
        else
            return cpu_pack<V>(std::array<u64, 2>{
                static_cast<u64>(ppc_u64(x)[0]) << shift,
                static_cast<u64>(ppc_u64(x)[1]) << shift
            });
#else
        return x;
#endif
    }
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (static_cast<u64>(Shift) >= bits) {
        return as<V>(ppc_zero_u8());
    }
    else {
        return left_shift_<ISA, T>(ppc_tag{}, x, static_cast<u32>(Shift));
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, u32 shift, M mask) noexcept {
    return ppc_selectz_raw(left_shift_<ISA, T>(ppc_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, u32 shift, M mask, V src) noexcept {
    return ppc_select_raw(left_shift_<ISA, T>(ppc_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return ppc_selectz_raw(left_shift_<ISA, T>(ppc_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(ppc_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return ppc_select_raw(left_shift_<ISA, T>(ppc_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

