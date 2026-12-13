#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_RISCV_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#include <src/raze/vx/hw/riscv/RiscvCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/riscv/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op, std::size_t vl) noexcept {
    if constexpr (vla_pred_type<M>) {
        return mask_ternarylogic_<ISA, N, T>(riscv_tag{}, rvv_to_pred<T>(x, vl), rvv_to_pred<T>(y, vl), rvv_to_pred<T>(z, vl), op, vl);
    }
    else {
        return ternarylogic_emulated_(x, y, z, op,
            [vl] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(riscv_tag{}, a, b, vl); },
            [vl] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(riscv_tag{}, a, b, vl); },
            [vl] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(riscv_tag{}, a, b, vl); },
            [vl] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(riscv_tag{}, a, b, vl); },
            [vl] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(riscv_tag{}, a, vl); },
            [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(riscv_tag{}); });
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    return mask_ternarylogic_<ISA, N, T>(riscv_tag{}, x, y, z, op, rvv_vl_for<M, T>());
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, std::size_t vl) noexcept {
    return mask_and_<ISA, T>(riscv_tag{}, mask_ternarylogic_<ISA, N, T>(riscv_tag{}, x, y, z, op, vl), mask, vl);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op, rvv_any_mask_type ControlMask>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_ternarylogic_<ISA, N, T>(riscv_tag{}, x, y, z, op, mask, rvv_vl_for<M, T>());
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, S src, std::size_t vl) noexcept {
    return mask_bitselect_<ISA, T>(riscv_tag{}, mask_ternarylogic_<ISA, N, T>(riscv_tag{}, x, y, z, op, vl), src, mask, vl);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, rvv_any_mask_type M, u8 Op, rvv_any_mask_type ControlMask, rvv_any_mask_type S>
raze_nodiscard raze_always_inline auto mask_ternarylogic_(riscv_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, S src) noexcept {
    return mask_ternarylogic_<ISA, N, T>(riscv_tag{}, x, y, z, op, mask, src, rvv_vl_for<M, T>());
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#endif
