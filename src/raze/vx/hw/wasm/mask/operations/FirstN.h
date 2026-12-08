#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/compare/Less.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, wasm_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(wasm_tag, u64 elements) noexcept {
    const u32 c = (elements > N) ? N : static_cast<u32>(elements);
    if constexpr (sizeof(T) == 1)      return wasm_u8x16_lt(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(c)));
    else if constexpr (sizeof(T) == 2) return wasm_u16x8_lt(wasm_iota_u16(), wasm_u16x8_splat(static_cast<u16>(c)));
    else if constexpr (sizeof(T) == 4) return wasm_u32x4_lt(wasm_iota_u32(), wasm_u32x4_splat(c));
    else                               return less_<ISA, u64>(wasm_tag{}, wasm_iota_u64(), wasm_u64x2_splat(static_cast<u64>(c)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
