#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SHUFFLE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/wasm/shuffle/Reverse.h>
#include <src/raze/vx/hw/wasm/shuffle/Splat.h>
#include <src/raze/vx/hw/wasm/shuffle/GenericShuffle.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <class Pattern>
    requires (native<pattern_vector_t<Pattern>> && sizeof(pattern_vector_t<Pattern>) == 16)
raze_nodiscard raze_always_inline pattern_vector_t<Pattern> shuffle_(wasm_tag, const pattern_vector_t<Pattern>& x, Pattern p) noexcept {
    if constexpr (is_reverse(p))    return reverse_(wasm_tag{}, x, p);
    else if constexpr (is_splat(p))return splat_(wasm_tag{}, x, p);
    else                           return generic_shuffle_(wasm_tag{}, x, p);
}

template <simd_type V, index_simd_type Index>
    requires (native<V> && sizeof(V) == 16 && index_type_for<Index, V>)
raze_nodiscard raze_always_inline V shuffle_(wasm_tag, const V& x, const Index& idx) noexcept {
    return generic_shuffle_(wasm_tag{}, x, idx);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
