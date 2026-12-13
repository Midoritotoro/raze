#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskTernarylogic.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/arm/sve/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, u8 Op>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(armsve_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    if constexpr (!sve_bool_type<M> && !vla_pred_type<M>) {
#if __RAZE_CUR_HAS_SVE2
        if constexpr (has_sve2<ISA>) {
            const auto ux = sve_u64(x);
            const auto uy = sve_u64(y);
            const auto uz = sve_u64(z);
            if constexpr (Op == 0xCA) return sve_ret<M>(svbsl_u64(uy, uz, ux));
            else if constexpr (Op == 0xAC) return sve_ret<M>(svbsl_u64(uz, uy, ux));
            else if constexpr (Op == 0xE4) return sve_ret<M>(svbsl_u64(ux, uy, uz));
            else if constexpr (Op == 0xD8) return sve_ret<M>(svbsl_u64(uy, ux, uz));
            else if constexpr (Op == 0xB8) return sve_ret<M>(svbsl_u64(uz, ux, uy));
            else if constexpr (Op == 0xE2) return sve_ret<M>(svbsl_u64(ux, uz, uy));
            else if constexpr (Op == 0x96) return sve_ret<M>(sveor3_u64(ux, uy, uz));
        }
#endif
    }
    return ternarylogic_emulated_(x, y, z, op,
        [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(armsve_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(armsve_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(armsve_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(armsve_tag{}, a, b); },
        [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(armsve_tag{}, a); },
        [] () raze_always_inline_lambda {
            using ZeroM = std::conditional_t<vla_pred_type<M>, svbool_t, M>;
            return mask_zero_<ISA, ZeroM>(armsve_tag{});
        });
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, u8 Op, sve_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(armsve_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    if constexpr (sve_mask_type<M>) {
        return mask_and_<ISA, T>(armsve_tag{}, mask_ternarylogic_<ISA, N, T>(armsve_tag{}, x, y, z, op), as<M>(mask));
    }
    else {
        return mask_and_<ISA, T>(armsve_tag{}, mask_ternarylogic_<ISA, N, T>(armsve_tag{}, x, y, z, op), mask);
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, sve_any_mask_type M, u8 Op, sve_any_mask_type ControlMask, sve_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(armsve_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, S src) noexcept {
    if constexpr (sve_mask_type<M>) {
        return mask_bitselect_<ISA, T>(armsve_tag{}, mask_ternarylogic_<ISA, N, T>(armsve_tag{}, x, y, z, op), src, as<M>(mask));
    }
    else {
        return mask_bitselect_<ISA, T>(armsve_tag{}, mask_ternarylogic_<ISA, N, T>(armsve_tag{}, x, y, z, op), src, mask);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
