#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_GREATEREQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_GREATEREQUAL_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/compare/Greater.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> greater_equal_(ppc_tag, V x, V y) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        return as<R>(vec_cmpge(ppc_f32(x), ppc_f32(y)));
    }
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) {
        return as<R>(vec_cmpge(ppc_f64(x), ppc_f64(y)));
    }
#endif
    else {
        const auto lt = ppc_u8(greater_<ISA, T>(ppc_tag{}, y, x));
        return as<R>(vec_nor(lt, lt));
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto greater_equal_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_mask_and(greater_equal_<ISA, T>(ppc_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

