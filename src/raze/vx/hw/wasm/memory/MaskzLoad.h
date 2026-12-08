#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_MASKZLOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_WASM_MEMORY_MASKZLOAD_H_
#include <src/raze/vx/hw/wasm/WasmCommon.h>
#include <src/raze/vx/hw/wasm/memory/Load.h>
#include <src/raze/vx/hw/wasm/memory/MaskLoad.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <src/raze/vx/hw/wasm/access/Insert.h>
#include <src/raze/vx/hw/wasm/mask/operations/AllOf.h>
#include <src/raze/vx/hw/wasm/mask/operations/ToBitmask.h>
#include <memory>

#if defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, bool Safe, wasm_mask_type M>
raze_nodiscard raze_always_inline V maskz_loadu_(wasm_tag, const void* mem, M mask) noexcept {
    if constexpr (!Safe) {
        return wasm_selectz_raw(loadu_<ISA, V>(wasm_tag{}, mem), mask);
    }
    else {
        constexpr u32 N = static_cast<u32>(16 / sizeof(T));
        if (all_of_<ISA, N, T>(wasm_tag{}, mask))
            return loadu_<ISA, V>(wasm_tag{}, mem);

        auto bits = wasm_to_bitmask_impl<ISA, T>(mask);
        if (!bits)
            return wasm_zero();

        V r = wasm_zero();
        const auto* ptr = static_cast<const T*>(mem);
        while (bits) {
            const u8 idx = static_cast<u8>(math::ctz_n_bits<ISA, N, true>(bits));
            insert_<ISA>(wasm_tag{}, r, idx, ptr[idx]);
            bits &= static_cast<decltype(bits)>(bits - 1);
        }
        return r;
    }
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, bool Safe, wasm_mask_type M>
raze_nodiscard raze_always_inline V maskz_loada_(wasm_tag, const void* mem, M mask) noexcept {
    if constexpr (!Safe)
        return wasm_selectz_raw(loada_<ISA, V>(wasm_tag{}, mem), mask);
    else
        return maskz_loadu_<ISA, V, T, Safe>(wasm_tag{}, std::assume_aligned<16>(mem), mask);
}

template <arch::ISA ISA, wasm_intrin_type V, arithmetic_type T, bool Safe, wasm_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(wasm_tag, const void* mem, M mask, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return maskz_loada_<ISA, V, T, Safe>(wasm_tag{}, mem, mask);
    else
        return maskz_loadu_<ISA, V, T, Safe>(wasm_tag{}, mem, mask);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, wasm_intrin_type V, wasm_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(wasm_tag, const void* mem, M mask, V src, Policy = Policy{}) noexcept {
    if constexpr (!std::same_as<Policy, unaligned_policy>)
        return mask_loada_<ISA, V, T, Safe>(wasm_tag{}, mem, mask, src);
    else
        return mask_loadu_<ISA, V, T, Safe>(wasm_tag{}, mem, mask, src);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#endif
