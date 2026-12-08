#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_GENERICSHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_GENERICSHUFFLE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/wasm/shuffle/Reverse.h>
#include <src/raze/vx/hw/wasm/shuffle/Splat.h>
#include <src/raze/vx/hw/wasm/shuffle/RotateLeft.h>
#include <src/raze/vx/hw/wasm/shuffle/RotateRight.h>
#include <src/raze/vx/hw/wasm/shuffle/SlideLeft.h>
#include <src/raze/vx/hw/wasm/shuffle/SlideRight.h>
#include <array>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
consteval auto wasm_make_shuffle_bytes_() noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype N = V::size();
    constexpr sizetype esz = sizeof(T);
    std::array<int, 16> bytes{};
    for (sizetype i = 0; i < N; ++i) {
        const sizetype src = Pattern::idxs[i];
        if (src >= N) {
            for (sizetype b = 0; b < esz; ++b)
                bytes[i * esz + b] = 16;
        }
        else {
            for (sizetype b = 0; b < esz; ++b)
                bytes[i * esz + b] = static_cast<int>(src * esz + b);
        }
    }
    return bytes;
}

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> generic_shuffle_(wasm_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    using V = pattern_vector_t<Pattern>;
    if constexpr (is_identity(p))          return x;
    else if constexpr (is_reverse(p))     return reverse_(wasm_tag{}, x, p);
    else if constexpr (is_splat(p))       return splat_(wasm_tag{}, x, p);
    else if constexpr (is_rotate_left(p)) return rotate_left_(wasm_tag{}, x, p);
    else if constexpr (is_rotate_right(p))return rotate_right_(wasm_tag{}, x, p);
    else if constexpr (is_slide_left(p))  return slide_left_(wasm_tag{}, x, p);
    else if constexpr (is_slide_right(p)) return slide_right_(wasm_tag{}, x, p);
    else {
        constexpr auto tbl = wasm_make_shuffle_bytes_<Pattern>();
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        s = wasm_i8x16_shuffle(s, wasm_zero(),
            tbl[0], tbl[1], tbl[2], tbl[3],
            tbl[4], tbl[5], tbl[6], tbl[7],
            tbl[8], tbl[9], tbl[10], tbl[11],
            tbl[12], tbl[13], tbl[14], tbl[15]);
        return r;
    }
}

template <simd_type V, index_simd_type Index>
    requires (native<V> && sizeof(V) == 16 && index_type_for<Index, V>)
raze_nodiscard raze_always_inline V generic_shuffle_(wasm_tag, const V& x, const Index& idx) noexcept {
    using T = typename V::value_type;
    const v128_t sx = ustorage(meta::get<0>(x));
    const v128_t sidx = ustorage(meta::get<0>(idx));
    V r = x;
    auto& dst = ustorage(meta::get<0>(r));

    if constexpr (sizeof(T) == 1) {
        dst = wasm_i8x16_swizzle(sx, sidx);
    }
    else if constexpr (sizeof(T) == 2) {
        const v128_t oob = wasm_u16x8_ge(sidx, wasm_u16x8_splat(8));
        const v128_t raw = wasm_i16x8_add(wasm_i16x8_mul(sidx, wasm_u16x8_splat(0x0202u)), wasm_u16x8_splat(0x0100u));
        const v128_t byte_idx = wasm_v128_bitselect(wasm_u16x8_splat(0x8080u), raw, oob);
        dst = wasm_i8x16_swizzle(sx, byte_idx);
    }
    else if constexpr (sizeof(T) == 4) {
        const v128_t oob = wasm_u32x4_ge(sidx, wasm_u32x4_splat(4));
        const v128_t raw = wasm_i32x4_add(wasm_i32x4_mul(sidx, wasm_u32x4_splat(0x04040404u)), wasm_u32x4_splat(0x03020100u));
        const v128_t byte_idx = wasm_v128_bitselect(wasm_u32x4_splat(0x80808080u), raw, oob);
        dst = wasm_i8x16_swizzle(sx, byte_idx);
    }
    else {
        const u64 i0 = wasm_u64x2_extract_lane(sidx, 0);
        const u64 i1 = wasm_u64x2_extract_lane(sidx, 1);
        const u64 v0 = wasm_u64x2_extract_lane(sx, 0);
        const u64 v1 = wasm_u64x2_extract_lane(sx, 1);
        const u64 r0 = (i0 == 0) ? v0 : ((i0 == 1) ? v1 : 0ull);
        const u64 r1 = (i1 == 0) ? v0 : ((i1 == 1) ? v1 : 0ull);
        dst = wasm_u64x2_make(r0, r1);
    }
    return r;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
