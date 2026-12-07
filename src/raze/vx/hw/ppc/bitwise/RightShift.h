#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_RIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_BITWISE_RIGHTSHIFT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Bitwise.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (std::is_signed_v<T>) {
        const u32 s = (shift >= bits) ? (bits - 1) : shift;
        if constexpr (sizeof(T) == 1)      return as<V>(vec_sra(ppc_s8(x), vec_splats(static_cast<u8>(s))));
        else if constexpr (sizeof(T) == 2) return as<V>(vec_sra(ppc_s16(x), vec_splats(static_cast<u16>(s))));
        else if constexpr (sizeof(T) == 4) return as<V>(vec_sra(ppc_s32(x), vec_splats(static_cast<u32>(s))));
        else {
#if RAZE_HAS_VSX_SUPPORT
            if constexpr (has_vsx_p8<ISA>)
                return as<V>(vec_sra(ppc_s64(x), vec_splats(static_cast<unsigned long long>(s))));
            else
                return as<V>(traits::ppc_s64_t{
                    static_cast<long long>(ppc_s64(x)[0]) >> s,
                    static_cast<long long>(ppc_s64(x)[1]) >> s
                });
#else
            return x;
#endif
        }
    }
    else {
        if (shift >= bits)
            return as<V>(ppc_zero_u8());
        if constexpr (sizeof(T) == 1)      return as<V>(vec_sr(ppc_u8(x), vec_splats(static_cast<u8>(shift))));
        else if constexpr (sizeof(T) == 2) return as<V>(vec_sr(ppc_u16(x), vec_splats(static_cast<u16>(shift))));
        else if constexpr (sizeof(T) == 4) return as<V>(vec_sr(ppc_u32(x), vec_splats(static_cast<u32>(shift))));
        else {
#if RAZE_HAS_VSX_SUPPORT
            if constexpr (has_vsx_p8<ISA>)
                return as<V>(vec_sr(ppc_u64(x), vec_splats(static_cast<unsigned long long>(shift))));
            else
                return as<V>(traits::ppc_u64_t{
                    static_cast<unsigned long long>(ppc_u64(x)[0]) >> shift,
                    static_cast<unsigned long long>(ppc_u64(x)[1]) >> shift
                });
#else
            return x;
#endif
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, std::integral_constant<Int, Shift>) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (Shift == 0) {
        return x;
    }
    else if constexpr (!std::is_signed_v<T> && static_cast<u64>(Shift) >= bits) {
        return as<V>(ppc_zero_u8());
    }
    else {
        constexpr u32 s = (static_cast<u64>(Shift) >= bits) ? (bits - 1) : static_cast<u32>(Shift);
        return right_shift_<ISA, T>(ppc_tag{}, x, s);
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, u32 shift, M mask) noexcept {
    return ppc_selectz_raw(right_shift_<ISA, T>(ppc_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, u32 shift, M mask, V src) noexcept {
    return ppc_select_raw(right_shift_<ISA, T>(ppc_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, std::integral_constant<Int, Shift> shift, M mask) noexcept {
    return ppc_selectz_raw(right_shift_<ISA, T>(ppc_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, std::integral Int, Int Shift, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(ppc_tag, V x, std::integral_constant<Int, Shift> shift, M mask, V src) noexcept {
    return ppc_select_raw(right_shift_<ISA, T>(ppc_tag{}, x, shift), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

