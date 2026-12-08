#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_REDUCE_FOLD_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/access/Extract.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(wasm_tag, V x, Reduce reduce) noexcept {
    if constexpr (sizeof(T) <= 8)
        x = reduce(x, wasm_i8x16_shuffle(x, x, 8,9,10,11,12,13,14,15, 0,1,2,3,4,5,6,7));
    if constexpr (sizeof(T) <= 4)
        x = reduce(x, wasm_i8x16_shuffle(x, x, 4,5,6,7, 0,1,2,3, 12,13,14,15, 8,9,10,11));
    if constexpr (sizeof(T) <= 2)
        x = reduce(x, wasm_i8x16_shuffle(x, x, 2,3, 0,1, 6,7, 4,5, 10,11, 8,9, 14,15, 12,13));
    if constexpr (sizeof(T) == 1)
        x = reduce(x, wasm_i8x16_shuffle(x, x, 1,0, 3,2, 5,4, 7,6, 9,8, 11,10, 13,12, 15,14));
    return extract_<ISA, T>(wasm_tag{}, x, std::integral_constant<sizetype, 0>{});
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
