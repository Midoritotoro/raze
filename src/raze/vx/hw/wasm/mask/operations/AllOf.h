#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(wasm_tag, M x) noexcept {
    constexpr sizetype total = 16 / sizeof(T);
    if constexpr (N == 0) {
        return true;
    }
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return wasm_u8x16_extract_lane(x, 0) != 0;
        else if constexpr (sizeof(T) == 2) return wasm_u16x8_extract_lane(x, 0) != 0;
        else if constexpr (sizeof(T) == 4) return wasm_u32x4_extract_lane(x, 0) != 0;
        else                               return wasm_u64x2_extract_lane(x, 0) != 0;
    }
    else if constexpr (N < total) {
        const v128_t pad = wasm_u8x16_ge(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(N * sizeof(T))));
        const v128_t padded = wasm_v128_or(x, pad);
        if constexpr (sizeof(T) == 1)      return wasm_i8x16_all_true(padded);
        else if constexpr (sizeof(T) == 2) return wasm_i16x8_all_true(padded);
        else if constexpr (sizeof(T) == 4) return wasm_i32x4_all_true(padded);
        else                               return wasm_i64x2_all_true(padded);
    }
    else {
        if constexpr (sizeof(T) == 1)      return wasm_i8x16_all_true(x);
        else if constexpr (sizeof(T) == 2) return wasm_i16x8_all_true(x);
        else if constexpr (sizeof(T) == 4) return wasm_i32x4_all_true(x);
        else                               return wasm_i64x2_all_true(x);
    }
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, wasm_mask_type M, wasm_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(wasm_tag, M x, ControlMask mask) noexcept {
    return all_of_<ISA, N, T>(wasm_tag{}, wasm_orc(x, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
