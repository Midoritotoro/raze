#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_EQUAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_EQUAL_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> equal_(ppc_tag, V x, V y) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vec_cmpeq(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vec_cmpeq(ppc_f64(x), ppc_f64(y)));
    else if constexpr (sizeof(T) == 8) {
        if constexpr (has_vsx_p8<ISA>) {
            return as<R>(vec_cmpeq(ppc_u64(x), ppc_u64(y)));
        }
        else {
            const auto eq32 = (traits::ppc_u32_t)vec_cmpeq(ppc_u32(x), ppc_u32(y));
            const auto swapped = (traits::ppc_u32_t)vec_perm(ppc_u8(eq32), ppc_u8(eq32),
                traits::ppc_u8_t{ 4,5,6,7, 0,1,2,3, 12,13,14,15, 8,9,10,11 });
            return as<R>(vec_and(eq32, swapped));
        }
    }
#endif
    else if constexpr (sizeof(T) == 1)         return as<R>(vec_cmpeq(ppc_u8(x), ppc_u8(y)));
    else if constexpr (sizeof(T) == 2)         return as<R>(vec_cmpeq(ppc_u16(x), ppc_u16(y)));
    else                                       return as<R>(vec_cmpeq(ppc_u32(x), ppc_u32(y)));
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto equal_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_mask_and(equal_<ISA, T>(ppc_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif
