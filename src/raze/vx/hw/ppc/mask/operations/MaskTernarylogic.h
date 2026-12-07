#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/ppc/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(ppc_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
#if RAZE_HAS_VSX_SUPPORT
    if constexpr (has_vsx_p10<ISA>) {
        return ppc_xxeval<Op>(x, y, z);
    }
    else
#endif
    {
        const auto ux = ppc_u8(x);
        const auto uy = ppc_u8(y);
        const auto uz = ppc_u8(z);

        if constexpr (Op == 0xCA)      return as<M>(vec_sel(uz, uy, ux));
        else if constexpr (Op == 0xAC) return as<M>(vec_sel(uy, uz, ux));
        else if constexpr (Op == 0xE4) return as<M>(vec_sel(uy, ux, uz));
        else if constexpr (Op == 0xD8) return as<M>(vec_sel(ux, uy, uz));
        else if constexpr (Op == 0xB8) return as<M>(vec_sel(ux, uz, uy));
        else if constexpr (Op == 0xE2) return as<M>(vec_sel(uz, ux, uy));
        else if constexpr (Op == 0xF3 && has_vsx_p8<ISA>) return as<M>(vec_orc(ux, uy));
        else if constexpr (Op == 0xF5 && has_vsx_p8<ISA>) return as<M>(vec_orc(ux, uz));
        else if constexpr (Op == 0xCF && has_vsx_p8<ISA>) return as<M>(vec_orc(uy, ux));
        else if constexpr (Op == 0xDD && has_vsx_p8<ISA>) return as<M>(vec_orc(uy, uz));
        else if constexpr (Op == 0xAF && has_vsx_p8<ISA>) return as<M>(vec_orc(uz, ux));
        else if constexpr (Op == 0xBB && has_vsx_p8<ISA>) return as<M>(vec_orc(uz, uy));
        else {
            return ternarylogic_emulated_(x, y, z, op,
                [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(ppc_tag{}, a, b); },
                [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(ppc_tag{}, a, b); },
                [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(ppc_tag{}, a, b); },
                [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(ppc_tag{}, a, b); },
                [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(ppc_tag{}, a); },
                [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(ppc_tag{}); });
        }
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, u8 Op, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(ppc_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(ppc_tag{}, mask_ternarylogic_<ISA, N, T>(ppc_tag{}, x, y, z, op), as<M>(mask));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, ppc_mask_type M, u8 Op, ppc_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(ppc_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(ppc_tag{}, mask_ternarylogic_<ISA, N, T>(ppc_tag{}, x, y, z, op), src, as<M>(mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

