#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_DIV_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_ARITHMETIC_DIV_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/construct/Broadcast.h>
#include <limits>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, V y) noexcept {
    if constexpr (std::is_same_v<T, f32>) return wasm_f32x4_div(x, y);
    else                                  return wasm_f64x2_div(x, y);
}

template <arch::ISA ISA, std::floating_point T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, T y) noexcept {
    return div_<ISA, T>(wasm_tag{}, x, broadcast_<ISA, V, T>(wasm_tag{}, y));
}

template <arch::ISA ISA, std::integral T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, V y) noexcept {
    const auto sx = cpu_unpack<T>(x);
    const auto sy = cpu_unpack<T>(y);
    std::array<T, 16 / sizeof(T)> out{};
    for (sizetype i = 0; i < (16 / sizeof(T)); ++i) {
        const T a = sx[i];
        const T b = sy[i];
        if (b == 0) {
            out[i] = T(0);
        }
        else if constexpr (std::is_signed_v<T>) {
            out[i] = (a == std::numeric_limits<T>::min() && b == T(-1)) ? a : static_cast<T>(a / b);
        }
        else {
            out[i] = static_cast<T>(a / b);
        }
    }
    return cpu_pack<V>(out);
}

template <arch::ISA ISA, std::integral T, wasm_intrin_type V>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, T y) noexcept {
    return div_<ISA, T>(wasm_tag{}, x, broadcast_<ISA, V, T>(wasm_tag{}, y));
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, V y, M mask) noexcept {
    return wasm_selectz_raw(div_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, V y, M mask, V src) noexcept {
    return wasm_select_raw(div_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, T y, M mask) noexcept {
    return wasm_selectz_raw(div_<ISA, T>(wasm_tag{}, x, y), mask);
}

template <arch::ISA ISA, arithmetic_type T, wasm_intrin_type V, wasm_mask_type M>
raze_nodiscard raze_always_inline V div_(wasm_tag, V x, T y, M mask, V src) noexcept {
    return wasm_select_raw(div_<ISA, T>(wasm_tag{}, x, y), src, mask);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
