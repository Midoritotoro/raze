#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDERIGHTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDERIGHTMERGE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(wasm_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    using T = typename V::value_type;
    if constexpr (Slide == 0) {
        return x;
    }
    else if constexpr (Slide >= V::size()) {
        return y;
    }
    else {
        constexpr u8 B = static_cast<u8>(Slide * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const v128_t sy = ustorage(meta::get<0>(y));
        const v128_t px = wasm_i8x16_swizzle(s, wasm_i8x16_sub(wasm_iota_u8(), wasm_u8x16_splat(B)));
        const v128_t py = wasm_i8x16_swizzle(sy, wasm_i8x16_add(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(16 - B))));
        s = wasm_v128_or(px, py);
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_merge_(wasm_tag, const V& x, const V& y, i32 sh) noexcept {
    using T = typename V::value_type;
    const i32 N = static_cast<i32>(V::size());
    if (sh <= 0)
        return x;
    if (sh >= N)
        return y;
    const u8 B = static_cast<u8>(sh * static_cast<i32>(sizeof(T)));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    const v128_t sy = ustorage(meta::get<0>(y));
    const v128_t px = wasm_i8x16_swizzle(s, wasm_i8x16_sub(wasm_iota_u8(), wasm_u8x16_splat(B)));
    const v128_t py = wasm_i8x16_swizzle(sy, wasm_i8x16_add(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(16 - B))));
    s = wasm_v128_or(px, py);
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
