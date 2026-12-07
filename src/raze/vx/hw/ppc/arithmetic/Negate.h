#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_NEGATE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ARITHMETIC_NEGATE_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/arithmetic/Sub.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline V negate_(ppc_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        return as<V>(vec_xor(ppc_u32(x), vec_splats(0x80000000u)));
    }
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) {
        return as<V>(vec_xor(ppc_u64(x), vec_splats(0x8000000000000000ull)));
    }
#endif
    else {
        return sub_<ISA, T>(ppc_tag{}, as<V>(ppc_zero_u8()), x);
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V negate_(ppc_tag, V x, M mask) noexcept {
    return ppc_selectz_raw(negate_<ISA, T>(ppc_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline V negate_(ppc_tag, V x, M mask, V src) noexcept {
    return ppc_select_raw(negate_<ISA, T>(ppc_tag{}, x), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

