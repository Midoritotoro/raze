#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_COPYSIGN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_COPYSIGN_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V copysign_(wasm_tag, V mag, V sgn) noexcept {
    if constexpr (std::is_same_v<T, f32>)
        return wasm_v128_bitselect(sgn, mag, wasm_u32x4_splat(0x80000000u));
    else
        return wasm_v128_bitselect(sgn, mag, wasm_u64x2_splat(0x8000000000000000ull));
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V copysign_(wasm_tag, V mag, V sgn, M mask) noexcept {
    return wasm_selectz_raw(copysign_<ISA, T>(wasm_tag{}, mag, sgn), mask);
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V copysign_(wasm_tag, V mag, V sgn, M mask, V src) noexcept {
    return wasm_select_raw(copysign_<ISA, T>(wasm_tag{}, mag, sgn), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
