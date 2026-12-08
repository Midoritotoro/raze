#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_HORIZONTALMIN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_HORIZONTALMIN_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/arithmetic/VerticalMin.h>
#include <src/raze/vx/hw/wasm/access/Extract.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline T horizontal_min_(wasm_tag, V x) noexcept {
    if constexpr (sizeof(T) == 8) {
        if constexpr (std::is_same_v<T, f64>) {
            const v128_t swapped = wasm_i64x2_shuffle(x, x, 1, 0);
            return wasm_f64x2_extract_lane(vertical_min_<ISA, f64>(wasm_tag{}, x, swapped), 0);
        }
        else {
            const T a = extract_<ISA, T>(wasm_tag{}, x, std::integral_constant<sizetype, 0>{});
            const T b = extract_<ISA, T>(wasm_tag{}, x, std::integral_constant<sizetype, 1>{});
            return a < b ? a : b;
        }
    }
    else {
        v128_t cur = vertical_min_<ISA, T>(wasm_tag{}, x, wasm_i8x16_shuffle(x, x, 8,9,10,11,12,13,14,15, 0,1,2,3,4,5,6,7));
        cur = vertical_min_<ISA, T>(wasm_tag{}, cur, wasm_i8x16_shuffle(cur, cur, 4,5,6,7, 0,1,2,3, 12,13,14,15, 8,9,10,11));
        if constexpr (sizeof(T) <= 2)
            cur = vertical_min_<ISA, T>(wasm_tag{}, cur, wasm_i8x16_shuffle(cur, cur, 2,3, 0,1, 6,7, 4,5, 10,11, 8,9, 14,15, 12,13));
        if constexpr (sizeof(T) == 1)
            cur = vertical_min_<ISA, T>(wasm_tag{}, cur, wasm_i8x16_shuffle(cur, cur, 1,0, 3,2, 5,4, 7,6, 9,8, 11,10, 13,12, 15,14));
        return extract_<ISA, T>(wasm_tag{}, cur, std::integral_constant<sizetype, 0>{});
    }
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(wasm_tag, V x, M mask) noexcept {
    return horizontal_min_<ISA, T>(wasm_tag{}, wasm_selectz_raw(x, mask));
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(wasm_tag, V x, M mask, V src) noexcept {
    return horizontal_min_<ISA, T>(wasm_tag{}, wasm_select_raw(x, src, mask));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
