#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_ISSUBNORMAL_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/bitwise/LeftShift.h>
#include <src/raze/vx/hw/ppc/compare/Equal.h>
#include <src/raze/vx/hw/ppc/compare/Less.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> is_subnormal_(ppc_tag, V x) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>) {
        const auto shifted = vec_sl(ppc_u32(x), vec_splats(u32(1)));
        const auto lt = (traits::ppc_u32_t)vec_cmplt(shifted, vec_splats(0x01000000u));
        const auto eq0 = (traits::ppc_u32_t)vec_cmpeq(shifted, as<traits::ppc_u32_t>(ppc_zero_u8()));
        return as<R>(vec_andc(lt, eq0));
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const auto shifted = left_shift_<ISA, u64>(ppc_tag{}, ppc_u64(x), u32(1));
        const auto lt = less_<ISA, u64>(ppc_tag{}, shifted, vec_splats(0x0020000000000000ull));
        const auto eq0 = equal_<ISA, u64>(ppc_tag{}, shifted, as<traits::ppc_u64_t>(ppc_zero_u8()));
        return as<R>(vec_andc(lt, eq0));
#else
        return R{};
#endif
    }
}

template <arch::ISA ISA, std::floating_point T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto is_subnormal_(ppc_tag, V x, M mask) noexcept {
    return ppc_mask_and(is_subnormal_<ISA, T>(ppc_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

