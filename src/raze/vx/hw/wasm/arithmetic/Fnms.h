#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_FNMS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_FNMS_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/arithmetic/Mul.h>
#include <src/raze/vx/hw/wasm/arithmetic/Add.h>
#include <src/raze/vx/hw/wasm/arithmetic/Negate.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V fnms_(wasm_tag, V x, V y, V z) noexcept {
#if RAZE_HAS_WASM_RELAXED_SIMD_SUPPORT
    if constexpr (has_wasm_relaxed_simd<ISA>) {
        if constexpr (std::is_same_v<T, f32>)      return wasm_f32x4_relaxed_nmadd(x, y, wasm_f32x4_neg(z));
        else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_relaxed_nmadd(x, y, wasm_f64x2_neg(z));
    }
#endif
    return negate_<ISA, T>(wasm_tag{}, add_<ISA, T>(wasm_tag{}, mul_<ISA, T>(wasm_tag{}, x, y), z));
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V fnms_(wasm_tag, V x, V y, V z, M mask) noexcept {
    return wasm_selectz_raw(fnms_<ISA, T>(wasm_tag{}, x, y, z), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V fnms_(wasm_tag, V x, V y, V z, M mask, V src) noexcept {
    return wasm_select_raw(fnms_<ISA, T>(wasm_tag{}, x, y, z), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
