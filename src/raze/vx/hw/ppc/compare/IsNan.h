#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISNAN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISNAN_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> is_nan_(ppc_tag, V x) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto eq = ppc_u8(vec_cmpeq(ppc_f32(x), ppc_f32(x)));
        return as<R>(vec_nor(eq, eq));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto eq = ppc_u8(vec_cmpeq(ppc_f64(x), ppc_f64(x)));
        return as<R>(vec_nor(eq, eq));
#else
        return R{};
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto is_nan_(ppc_tag, V x, M mask) noexcept {
    return ppc_mask_and(is_nan_<ISA, T>(ppc_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

