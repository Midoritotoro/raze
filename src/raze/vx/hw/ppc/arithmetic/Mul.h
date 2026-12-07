#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_MUL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_MUL_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V mul_(ppc_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vec_mul(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_mul(ppc_f64(x), ppc_f64(y)));
    else if constexpr (sizeof(T) == 8)         return as<V>(ppc_u64(x) * ppc_u64(y));
#endif
    else if constexpr (sizeof(T) == 1)         return as<V>(ppc_u8(x) * ppc_u8(y));
    else if constexpr (sizeof(T) == 2)         return as<V>(vec_mladd(ppc_u16(x), ppc_u16(y), as<traits::ppc_u16_t>(ppc_zero_u8())));
    else                                       return as<V>(ppc_u32(x) * ppc_u32(y));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V mul_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_selectz_raw(mul_<ISA, T>(ppc_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V mul_(ppc_tag, V x, V y, M mask, V src) noexcept {
    return ppc_select_raw(mul_<ISA, T>(ppc_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

