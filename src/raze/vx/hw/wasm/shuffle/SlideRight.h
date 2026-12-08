#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDERIGHT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> slide_right_(wasm_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr sizetype raw_shift = get_slide_right_shift(p);
    constexpr sizetype shift = (raw_shift == shuffle_zero) ? V::size() : raw_shift;

    if constexpr (shift == 0) {
        return x;
    }
    else if constexpr (shift >= V::size()) {
        V r{};
        ustorage(meta::get<0>(r)) = wasm_zero();
        return r;
    }
    else {
        const u8 bytes = static_cast<u8>(shift * sizeof(T));
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        const v128_t idx = wasm_i8x16_sub(wasm_iota_u8(), wasm_u8x16_splat(bytes));
        s = wasm_i8x16_swizzle(s, idx);
        return r;
    }
}

template <simd_type V>
    requires (native<V> && sizeof(V) == 16)
raze_nodiscard raze_always_inline V slide_right_(wasm_tag, const V& x, i32 shift) noexcept {
    using T = typename V::value_type;
    if (shift <= 0)
        return x;
    const i32 byte_shift = shift * static_cast<i32>(sizeof(T));
    V r = x;
    auto& s = ustorage(meta::get<0>(r));
    if (byte_shift >= 16) {
        s = wasm_zero();
    }
    else {
        const v128_t idx = wasm_i8x16_sub(wasm_iota_u8(), wasm_u8x16_splat(static_cast<u8>(byte_shift)));
        s = wasm_i8x16_swizzle(s, idx);
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
