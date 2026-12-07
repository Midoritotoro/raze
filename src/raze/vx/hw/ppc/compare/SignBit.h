#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_SIGNBIT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_SIGNBIT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/compare/Less.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> signbit_(ppc_tag, V x) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        return as<R>(vec_cmplt(ppc_s32(x), vec_splats(i32(0))));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        return as<R>(less_<ISA, i64>(ppc_tag{}, ppc_s64(x), as<traits::ppc_s64_t>(ppc_zero_u8())));
#else
        return R{};
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto signbit_(ppc_tag, V x, M mask) noexcept {
    return ppc_mask_and(signbit_<ISA, T>(ppc_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

