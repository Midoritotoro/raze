#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_LOADMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_LOADMASK_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/wasm/memory/Load.h>
#include <cstring>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, wasm_mask_type M, arithmetic_type T, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline M load_mask_(wasm_tag, const bool* mem, Policy = Policy{}) noexcept {
    if constexpr (sizeof(T) == 1) {
        v128_t raw = wasm_zero();
        if constexpr (N == 16) {
            raw = load_<ISA, v128_t>(wasm_tag{}, mem, Policy{});
        }
        else {
            alignas(16) u8 buf[16]{};
            for (u32 i = 0; i < N; ++i)
                buf[i] = static_cast<u8>(mem[i]);
            raw = loada_<ISA, v128_t>(wasm_tag{}, buf);
        }
        return wasm_i8x16_ne(raw, wasm_zero());
    }
    else if constexpr (sizeof(T) == 2) {
        alignas(16) u8 buf[16]{};
        std::memcpy(buf, mem, N < 8 ? N : 8);
        const v128_t w16 = wasm_u16x8_extend_low_u8x16(loada_<ISA, v128_t>(wasm_tag{}, buf));
        return wasm_i16x8_ne(w16, wasm_zero());
    }
    else if constexpr (sizeof(T) == 4) {
        alignas(16) u8 buf[16]{};
        std::memcpy(buf, mem, N < 4 ? N : 4);
        const v128_t w16 = wasm_u16x8_extend_low_u8x16(loada_<ISA, v128_t>(wasm_tag{}, buf));
        const v128_t w32 = wasm_u32x4_extend_low_u16x8(w16);
        return wasm_i32x4_ne(w32, wasm_zero());
    }
    else {
        const u64 b0 = (N >= 1 && mem[0]) ? ~u64(0) : 0ull;
        const u64 b1 = (N >= 2 && mem[1]) ? ~u64(0) : 0ull;
        return wasm_u64x2_make(b0, b1);
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
