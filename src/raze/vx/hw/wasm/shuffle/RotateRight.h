#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_ROTATERIGHT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_ROTATERIGHT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> rotate_right_(wasm_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept ]
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
{
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;

    constexpr sizetype shift = get_rotate_right_shift(p) % V::size();

    if constexpr (shift == 0) return x;
    else {
        const u8 bytes = static_cast<u8>((16u - shift * sizeof(T)) & 15u);
        V r = x;

        auto& s = ustorage(meta::get<0>(r));
        const auto idx = wasm_v128_and(wasm_i8x16_add(wasm_iota_u8(), wasm_u8x16_splat(bytes)), wasm_u8x16_splat(15));
        s = wasm_i8x16_swizzle(s, idx);
        
        return r;
    }
}

template <simd_type V>
raze_nodiscard raze_always_inline V rotate_right_(wasm_tag, const V& x, i32 shift) noexcept
    requires (native<V> && sizeof(V) == 16)
{
    using T = typename V::value_type;
    constexpr u32 N = static_cast<u32>(V::size());

    const u32 sh = static_cast<u32>(shift) % N;
    const u8 byte_shift = static_cast<u8>((16u - sh * sizeof(T)) & 15u);
    auto r = x;

    auto& s = ustorage(meta::get<0>(r));
    const v128_t idx = wasm_v128_and(wasm_i8x16_add(wasm_iota_u8(), wasm_u8x16_splat(byte_shift)), wasm_u8x16_splat(15));
    s = wasm_i8x16_swizzle(s, idx);

    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
