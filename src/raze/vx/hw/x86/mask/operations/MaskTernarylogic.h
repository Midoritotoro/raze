#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MASK_OPERATIONS_MASKTERNARYLOGIC_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/x86/bitwise/Ternarylogic.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/mask/operations/MaskBitSelectz.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, u8 Op>
raze_always_inline M mask_ternarylogic_(M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    if constexpr (intrin_type<M>) return ternarylogic_<ISA, T>(x, y, z, op);
    else return ternarylogic_emulated_(x, y, z, op, 
        [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(a, b); },
        [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(a); },
        []() raze_always_inline_lambda { return static_cast<M>(0); });
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask, u8 Op>
raze_always_inline M mask_ternarylogic_(M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_bitselectz_<ISA, T>(mask_ternarylogic_<ISA, N, T>(x, y, z, op), mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, raw_mask_type M, raw_mask_type ControlMask, u8 Op>
raze_always_inline M mask_ternarylogic_(M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(mask_ternarylogic_<ISA, N, T>(x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
