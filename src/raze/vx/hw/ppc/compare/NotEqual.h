#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_NOTEQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_NOTEQUAL_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/compare/Equal.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> not_equal_(ppc_tag, V x, V y) noexcept {
    using R = ppc_mask_vec_t<T>;
    const auto eq = ppc_u8(equal_<ISA, T>(ppc_tag{}, x, y));
    return as<R>(vec_nor(eq, eq));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto not_equal_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_mask_and(not_equal_<ISA, T>(ppc_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

