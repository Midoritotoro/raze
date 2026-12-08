#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_MASKTERNARYLOGIC_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskBroadcast.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskOr.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskXor.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskNot.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAndnot.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskBitSelect.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, u8 Op>
raze_nodiscard raze_always_inline M mask_ternarylogic_(wasm_tag, M x, M y, M z, std::integral_constant<u8, Op> op) noexcept {
    if constexpr (Op == 0xCA)      return wasm_v128_bitselect(y, z, x);
    else if constexpr (Op == 0xAC) return wasm_v128_bitselect(z, y, x);
    else if constexpr (Op == 0xE4) return wasm_v128_bitselect(x, y, z);
    else if constexpr (Op == 0xD8) return wasm_v128_bitselect(y, x, z);
    else if constexpr (Op == 0xB8) return wasm_v128_bitselect(z, x, y);
    else if constexpr (Op == 0xE2) return wasm_v128_bitselect(x, z, y);
    else {
        return ternarylogic_emulated_(x, y, z, op,
            [] (auto a, auto b) raze_always_inline_lambda { return mask_or_<ISA, T>(wasm_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_xor_<ISA, T>(wasm_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_and_<ISA, T>(wasm_tag{}, a, b); },
            [] (auto a, auto b) raze_always_inline_lambda { return mask_andnot_<ISA, T>(wasm_tag{}, a, b); },
            [] (auto a) raze_always_inline_lambda { return mask_not_<ISA, N, T>(wasm_tag{}, a); },
            [] () raze_always_inline_lambda { return mask_zero_<ISA, M>(wasm_tag{}); });
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, u8 Op, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(wasm_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask) noexcept {
    return mask_and_<ISA, T>(wasm_tag{}, mask_ternarylogic_<ISA, N, T>(wasm_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, u8 Op, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline M mask_ternarylogic_(wasm_tag, M x, M y, M z, std::integral_constant<u8, Op> op, ControlMask mask, M src) noexcept {
    return mask_bitselect_<ISA, T>(wasm_tag{}, mask_ternarylogic_<ISA, N, T>(wasm_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
