#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_TOVECTOR_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_TOVECTOR_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline V to_vector_(wasm_tag, M mask) noexcept {
    return mask;
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, std::unsigned_integral M>
raze_nodiscard raze_always_inline V to_vector_(wasm_tag, M mask) noexcept {
    if constexpr (sizeof(T) == 1) {
        const v128_t mvec = wasm_u16x8_splat(static_cast<u16>(mask));
        const v128_t bytes = wasm_i8x16_shuffle(mvec, mvec, 0,0,0,0,0,0,0,0, 1,1,1,1,1,1,1,1);
        const v128_t weights = wasm_u8x16_const(
            0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80,
            0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80);
        return wasm_i8x16_eq(wasm_v128_and(bytes, weights), weights);
    }
    else if constexpr (sizeof(T) == 2) {
        const v128_t weights = wasm_u16x8_const(1, 2, 4, 8, 16, 32, 64, 128);
        return wasm_i16x8_eq(wasm_v128_and(wasm_u16x8_splat(static_cast<u16>(mask)), weights), weights);
    }
    else if constexpr (sizeof(T) == 4) {
        const v128_t weights = wasm_u32x4_const(1, 2, 4, 8);
        return wasm_i32x4_eq(wasm_v128_and(wasm_u32x4_splat(static_cast<u32>(mask)), weights), weights);
    }
    else {
        const v128_t weights = wasm_u64x2_const(1, 2);
        return wasm_i64x2_eq(wasm_v128_and(wasm_u64x2_splat(static_cast<u64>(mask)), weights), weights);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
