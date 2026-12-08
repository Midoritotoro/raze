#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISINF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISINF_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> is_inf_(wasm_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const v128_t shifted = wasm_i32x4_shl(x, 1);
        return wasm_i32x4_eq(shifted, wasm_u32x4_splat(0xFF000000u));
    }
    else {
        const v128_t shifted = wasm_i64x2_shl(x, 1);
        return wasm_i64x2_eq(shifted, wasm_u64x2_splat(0xFFE0000000000000ull));
    }
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto is_inf_(wasm_tag, V x, M mask) noexcept {
    return wasm_v128_and(is_inf_<ISA, T>(wasm_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
