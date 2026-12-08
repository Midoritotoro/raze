#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_BITRIGHTSHIFT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskBroadcast.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline M mask_rshift_(wasm_tag, M x, i32 shift) noexcept {
    if (shift <= 0)
        return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    if (byte_shift >= 16)
        return mask_zero_<ISA, M>(wasm_tag{});
    const v128_t idx = wasm_i8x16_add(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(byte_shift)));
    return wasm_i8x16_swizzle(x, idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
