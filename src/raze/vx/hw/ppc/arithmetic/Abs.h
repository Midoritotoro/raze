#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_ABS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_ABS_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V abs_(ppc_tag, V x) noexcept {
    if constexpr (std::is_unsigned_v<T>)       return x;
    else if constexpr (std::is_same_v<T, f32>) return as<V>(vec_abs(ppc_f32(x)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_abs(ppc_f64(x)));
    else if constexpr (sizeof(T) == 8) {
        if constexpr (has_vsx_p8<ISA>) {
            return as<V>(vec_abs(ppc_s64(x)));
        }
        else {
            const auto sx = ppc_s64(x);
            return as<V>(traits::ppc_s64_t{ sx[0] < 0 ? -sx[0] : sx[0], sx[1] < 0 ? -sx[1] : sx[1] });
        }
    }
#endif
    else if constexpr (sizeof(T) == 1)         return as<V>(vec_abs(ppc_s8(x)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vec_abs(ppc_s16(x)));
    else                                       return as<V>(vec_abs(ppc_s32(x)));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V abs_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(abs_<ISA, T>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V abs_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(abs_<ISA, T>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

