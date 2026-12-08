#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_LOAD_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <memory>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V>
raze_nodiscard raze_always_inline V loada_(wasm_tag, const void* mem) noexcept {
    return wasm_v128_load(std::assume_aligned<16>(mem));
}

template <arch::ISA ISA, wasm_intrin_type V>
raze_nodiscard raze_always_inline V loadu_(wasm_tag, const void* mem) noexcept {
    return wasm_v128_load(mem);
}

template <arch::ISA ISA, wasm_intrin_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(wasm_tag, const void* mem, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return loada_<ISA, V>(wasm_tag{}, mem);
    else
        return loadu_<ISA, V>(wasm_tag{}, mem);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
