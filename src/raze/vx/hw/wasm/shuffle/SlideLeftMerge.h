#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDELEFTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_SHUFFLE_SLIDELEFTMERGE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/wasm/shuffle/SlideRightMerge.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_left_merge_(wasm_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept
    requires (native<V> && sizeof(V) == 16)
{
    return slide_right_merge_(wasm_tag{}, y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_left_merge_(wasm_tag, const V& x, const V& y, i32 sh) noexcept
    requires (native<V> && sizeof(V) == 16)
{
    return slide_right_merge_(wasm_tag{}, y, x, static_cast<i32>(V::size()) - sh);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
