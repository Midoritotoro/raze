#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_STOREMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_STOREMASK_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/wasm/memory/Store.h>
#include <cstring>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, arithmetic_type T, wasm_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_mask_(wasm_tag, bool* mem, M mask, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        const v128_t bits = wasm_v128_and(mask, wasm_u8x16_splat(1));
        if constexpr (N == 16) {
            store_(wasm_tag{}, mem, bits, Policy{});
        }
        else {
            alignas(16) u8 buf[16];
            storea_(wasm_tag{}, buf, bits);
            std::memcpy(mem, buf, N);
        }
    }
    else if constexpr (sizeof(T) == 2) {
        const v128_t nz = wasm_i16x8_ne(mask, wasm_zero());
        const v128_t b16 = wasm_v128_and(nz, wasm_u16x8_splat(1));
        const v128_t bits = wasm_i8x16_shuffle(b16, b16, 0,2,4,6,8,10,12,14, 0,2,4,6,8,10,12,14);
        alignas(16) u8 buf[16];
        storea_(wasm_tag{}, buf, bits);
        std::memcpy(mem, buf, N < 8 ? N : 8);
    }
    else if constexpr (sizeof(T) == 4) {
        const v128_t nz = wasm_i32x4_ne(mask, wasm_zero());
        const v128_t b32 = wasm_v128_and(nz, wasm_u32x4_splat(1));
        const v128_t bits = wasm_i8x16_shuffle(b32, b32, 0,4,8,12, 0,4,8,12, 0,4,8,12, 0,4,8,12);
        alignas(16) u8 buf[16];
        storea_(wasm_tag{}, buf, bits);
        std::memcpy(mem, buf, N < 4 ? N : 4);
    }
    else {
        if constexpr (N >= 1) mem[0] = (wasm_u64x2_extract_lane(mask, 0) != 0);
        if constexpr (N >= 2) mem[1] = (wasm_u64x2_extract_lane(mask, 1) != 0);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
