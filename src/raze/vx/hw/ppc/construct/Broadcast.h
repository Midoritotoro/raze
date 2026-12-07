#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_BROADCAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_CONSTRUCT_BROADCAST_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(ppc_tag, T value) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return as<V>(vec_splats(value));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<V>(vec_splats(value));
    else if constexpr (sizeof(T) == 8)         return as<V>(vec_splats(static_cast<unsigned long long>(value)));
#endif
    else if constexpr (sizeof(T) == 1)         return as<V>(vec_splats(static_cast<u8>(value)));
    else if constexpr (sizeof(T) == 2)         return as<V>(vec_splats(static_cast<u16>(value)));
    else                                       return as<V>(vec_splats(static_cast<u32>(value)));
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(ppc_tag, T value, M mask) noexcept {
    return ppc_selectz_raw(broadcast_<ISA, V, T>(ppc_tag{}, value), mask);
}

template <arch::ISA ISA, ppc_intrin_type V, arithmetic_type T, ppc_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(ppc_tag, T value, M mask, V src) noexcept {
    return ppc_select_raw(broadcast_<ISA, V, T>(ppc_tag{}, value), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

