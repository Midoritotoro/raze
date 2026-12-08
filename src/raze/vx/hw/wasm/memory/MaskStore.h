#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_MASKSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_MASKSTORE_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/memory/Load.h>
#include <src/raze/vx/hw/wasm/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/wasm/access/Extract.h>
#include <src/raze/vx/hw/wasm/mask/operations/AllOf.h>
#include <src/raze/vx/hw/wasm/mask/operations/ToBitmask.h>
#include <memory>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, bool Safe, wasm_intrin_type V, wasm_mask_type M>
raze_always_inline void mask_storeu_(wasm_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loadu_<ISA, V>(wasm_tag{}, mem);
        storeu_(wasm_tag{}, mem, wasm_select_raw(x, cur, mask));
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(wasm_tag{}, mask)) {
            storeu_(wasm_tag{}, mem, x);
            return;
        }
        auto bits = wasm_to_bitmask_impl<ISA, T>(mask);
        if (!bits)
            return;

        auto* ptr = static_cast<T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            ptr[idx] = extract_<ISA, T>(wasm_tag{}, x, idx);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, wasm_intrin_type V, wasm_mask_type M>
raze_always_inline void mask_storea_(wasm_tag, void* mem, M mask, V x) noexcept {
    if constexpr (!Safe) {
        const V cur = loada_<ISA, V>(wasm_tag{}, mem);
        storea_(wasm_tag{}, mem, wasm_select_raw(x, cur, mask));
    }
    else {
        mask_storeu_<ISA, T, Safe>(wasm_tag{}, std::assume_aligned<16>(mem), mask, x);
    }
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, wasm_intrin_type V, wasm_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(wasm_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        mask_storea_<ISA, T, Safe>(wasm_tag{}, mem, mask, x);
    else
        mask_storeu_<ISA, T, Safe>(wasm_tag{}, mem, mask, x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
