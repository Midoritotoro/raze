#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISSUBNORMAL_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_COMPARE_ISSUBNORMAL_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/mask/operations/MaskAnd.h>
#include <src/raze/vx/hw/wasm/compare/Less.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline wasm_mask_vec_t<T> is_subnormal_(wasm_tag, V x) noexcept {
    if constexpr (std::is_same_v<T, f32>) {
        const v128_t shifted = wasm_i32x4_shl(x, 1);
        const v128_t lt = wasm_u32x4_lt(shifted, wasm_u32x4_splat(0x01000000u));
        const v128_t eq0 = wasm_i32x4_eq(shifted, wasm_zero());
        return wasm_v128_andnot(lt, eq0);
    }
    else {
        const v128_t shifted = wasm_i64x2_shl(x, 1);
        const v128_t lt = less_<ISA, u64>(wasm_tag{}, shifted, wasm_u64x2_splat(0x0020000000000000ull));
        const v128_t eq0 = wasm_i64x2_eq(shifted, wasm_zero());
        return wasm_v128_andnot(lt, eq0);
    }
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline auto is_subnormal_(wasm_tag, V x, M mask) noexcept {
    return wasm_v128_and(is_subnormal_<ISA, T>(wasm_tag{}, x), mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
