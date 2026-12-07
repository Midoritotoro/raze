#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_GREATER_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_COMPARE_GREATER_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline ppc_mask_vec_t<T> greater_(ppc_tag, V x, V y) noexcept {
    using R = ppc_mask_vec_t<T>;
    if constexpr (std::is_same_v<T, f32>)      return as<R>(vec_cmpgt(ppc_f32(x), ppc_f32(y)));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return as<R>(vec_cmpgt(ppc_f64(x), ppc_f64(y)));
    else if constexpr (sizeof(T) == 8) {
        if constexpr (has_vsx_p8<ISA>) {
            if constexpr (std::is_signed_v<T>) return as<R>(vec_cmpgt(ppc_s64(x), ppc_s64(y)));
            else                               return as<R>(vec_cmpgt(ppc_u64(x), ppc_u64(y)));
        }
        else {
            const auto sx = ppc_s64(x);
            const auto sy = ppc_s64(y);
            const auto ux = ppc_u64(x);
            const auto uy = ppc_u64(y);
            const traits::ppc_u64_t r = std::is_signed_v<T>
                ? traits::ppc_u64_t{ (sx[0] > sy[0]) ? ~0ull : 0ull, (sx[1] > sy[1]) ? ~0ull : 0ull }
                : traits::ppc_u64_t{ (ux[0] > uy[0]) ? ~0ull : 0ull, (ux[1] > uy[1]) ? ~0ull : 0ull };
            return as<R>(r);
        }
    }
#endif
    else if constexpr (std::is_signed_v<T>) {
        if constexpr (sizeof(T) == 1)      return as<R>(vec_cmpgt(ppc_s8(x), ppc_s8(y)));
        else if constexpr (sizeof(T) == 2) return as<R>(vec_cmpgt(ppc_s16(x), ppc_s16(y)));
        else                               return as<R>(vec_cmpgt(ppc_s32(x), ppc_s32(y)));
    }
    else {
        if constexpr (sizeof(T) == 1)      return as<R>(vec_cmpgt(ppc_u8(x), ppc_u8(y)));
        else if constexpr (sizeof(T) == 2) return as<R>(vec_cmpgt(ppc_u16(x), ppc_u16(y)));
        else                               return as<R>(vec_cmpgt(ppc_u32(x), ppc_u32(y)));
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, ppc_mask_type M>
raze_nodiscard raze_always_inline auto greater_(ppc_tag, V x, V y, M mask) noexcept {
    return ppc_mask_and(greater_<ISA, T>(ppc_tag{}, x, y), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

