#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline auto wasm_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = 16 / sizeof(T);
    using MaskType = mmask_for_elements_t<N>;
    return static_cast<MaskType>(wasm_bitmask<T>(m));
}

template <arch::ISA ISA, arithmetic_type T, wasm_mask_type M>
raze_nodiscard raze_always_inline auto to_bitmask_(wasm_tag, M x) noexcept {
    return wasm_to_bitmask_impl<ISA, T>(x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
