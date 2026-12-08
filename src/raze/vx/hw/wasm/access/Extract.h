#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ACCESS_EXTRACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ACCESS_EXTRACT_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V>
raze_nodiscard raze_always_inline T extract_(wasm_tag, V v, u8 i) noexcept {
    return wasm_extract_runtime<T>(v, i);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(wasm_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return wasm_f32x4_extract_lane(v, static_cast<int>(I));
    else if constexpr (std::is_same_v<T, f64>) return wasm_f64x2_extract_lane(v, static_cast<int>(I));
    else if constexpr (sizeof(T) == 1)         return math::bit_cast<T>(wasm_u8x16_extract_lane(v, static_cast<int>(I)));
    else if constexpr (sizeof(T) == 2)         return math::bit_cast<T>(wasm_u16x8_extract_lane(v, static_cast<int>(I)));
    else if constexpr (sizeof(T) == 4)         return math::bit_cast<T>(wasm_u32x4_extract_lane(v, static_cast<int>(I)));
    else                                       return math::bit_cast<T>(wasm_u64x2_extract_lane(v, static_cast<int>(I)));
}

template <wasm_intrin_type Extract, arch::ISA ISA, wasm_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(wasm_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    static_assert(sizeof(V) == sizeof(Extract) && I == 0);
    return v;
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
