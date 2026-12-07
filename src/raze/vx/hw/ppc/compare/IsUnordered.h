#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISUNORDERED_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISUNORDERED_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> is_unordered_(ppc_tag, V x, V y) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto ord = vec_and(ppc_u8(vec_cmpeq(ppc_f32(x), ppc_f32(x))), ppc_u8(vec_cmpeq(ppc_f32(y), ppc_f32(y))));
        return as<R>(vec_nor(ord, ord));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto ord = vec_and(ppc_u8(vec_cmpeq(ppc_f64(x), ppc_f64(x))), ppc_u8(vec_cmpeq(ppc_f64(y), ppc_f64(y))));
        return as<R>(vec_nor(ord, ord));
#else
        return R{};
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto is_unordered_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_mask_and(is_unordered_<ISA, T>(ppc_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

