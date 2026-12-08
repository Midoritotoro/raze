#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SPLAT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SPLAT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> splat_(wasm_tag, const pattern_vector_t<Pattern>& x, Pattern) noexcept {
    using V = pattern_vector_t<Pattern>;
    using T = typename V::value_type;
    constexpr sizetype idx = Pattern::template at<0>();

    if constexpr (idx >= V::size()) {
        V r{};
        auto& s = ustorage(meta::get<0>(r));
        s = wasm_zero();
        return r;
    }
    else {
        V r = x;
        auto& s = ustorage(meta::get<0>(r));
        constexpr int L = static_cast<int>(idx);

        if constexpr (sizeof(T) == 1)      s = wasm_i8x16_shuffle(s, s, L,L,L,L, L,L,L,L, L,L,L,L, L,L,L,L);
        else if constexpr (sizeof(T) == 2) s = wasm_i16x8_shuffle(s, s, L,L,L,L, L,L,L,L);
        else if constexpr (sizeof(T) == 4) s = wasm_i32x4_shuffle(s, s, L,L,L,L);
        else                               s = wasm_i64x2_shuffle(s, s, L,L);
        return r;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
