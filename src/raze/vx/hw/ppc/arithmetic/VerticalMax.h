#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_VERTICALMAX_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_VERTICALMAX_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/compare/Greater.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V vertical_max_(ppc_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vec_max(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_max(ppc_f64(x), ppc_f64(y)));
    else if constexpr (sizeof(T) == 8) {
        if constexpr (has_vsx_p8<ISA>) {
            if constexpr (std::is_signed_v<T>) return as<V>(vec_max(ppc_s64(x), ppc_s64(y)));
            else                               return as<V>(vec_max(ppc_u64(x), ppc_u64(y)));
        }
        else {
            const auto gt = greater_<ISA, T>(ppc_tag{}, x, y);
            return ppc_select_raw(x, y, gt);
        }
    }
#endif
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return as<V>(vec_max(ppc_s8(x), ppc_s8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vec_max(ppc_s16(x), ppc_s16(y)));
        else                               return as<V>(vec_max(ppc_s32(x), ppc_s32(y)));
    }
    else {
        if constexpr (sizeof(T) == 1)      return as<V>(vec_max(ppc_u8(x), ppc_u8(y)));
        else if constexpr (sizeof(T) == 2) return as<V>(vec_max(ppc_u16(x), ppc_u16(y)));
        else                               return as<V>(vec_max(ppc_u32(x), ppc_u32(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_selectz_raw(vertical_max_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V vertical_max_(ppc_tag, V x, V y, M mask, V src) noexcept {
    return ppc_select_raw(vertical_max_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

