#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_STORE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <wasm_intrin_type V>
raze_always_inline void storea_(wasm_tag, void* mem, V x) noexcept {
    wasm_v128_store(std::assume_aligned<16>(mem), x);
}

template <wasm_intrin_type V>
raze_always_inline void storeu_(wasm_tag, void* mem, V x) noexcept {
    wasm_v128_store(mem, x);
}

template <wasm_intrin_type V, class Policy = unaligned_policy>
raze_always_inline void store_(wasm_tag, void* mem, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        storea_(wasm_tag{}, mem, x);
    else
        storeu_(wasm_tag{}, mem, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
