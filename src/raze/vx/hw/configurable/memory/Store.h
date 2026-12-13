#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_STORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_STORE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/memory/AlignedOption.h>
#include <src/raze/algorithm/AdvanceBytes.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Memory.h>
#include <src/raze/vx/hw/arm/neon/memory/Store.h>
#include <src/raze/vx/hw/arm/sve/memory/Store.h>
#include <src/raze/vx/hw/ppc/memory/Store.h>
#include <src/raze/vx/hw/riscv/memory/Store.h>
#include <src/raze/vx/hw/wasm/memory/Store.h>
#include <src/raze/vx/hw/arm/neon/memory/MaskStore.h>
#include <src/raze/vx/hw/arm/sve/memory/MaskStore.h>
#include <src/raze/vx/hw/ppc/memory/MaskStore.h>
#include <src/raze/vx/hw/riscv/memory/MaskStore.h>
#include <src/raze/vx/hw/wasm/memory/MaskStore.h>
#include <src/raze/vx/hw/arm/neon/merge/Select.h>
#include <src/raze/vx/hw/arm/sve/merge/Select.h>
#include <src/raze/vx/hw/ppc/merge/Select.h>
#include <src/raze/vx/hw/riscv/merge/Select.h>
#include <src/raze/vx/hw/wasm/merge/Select.h>
#include <src/raze/vx/hw/cpu/Merge.h>
#include <src/raze/vx/hw/x86/memory/Store.h>
#include <src/raze/vx/hw/x86/memory/MaskStore.h>
#include <src/raze/vx/hw/x86/merge/Select.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_store_t : options::conditional_callable<configurable_store_t, Options, aligned_option, safe_option> {
    template <any_iterator_or_pointer Mem, class V>
        requires (simd_type<V> || vla_simd_type<V>)
    raze_always_inline void operator()(Mem it, const V& x) const noexcept {
        return options::dispatch_call(*this, it, x);
    }

    template <any_iterator_or_pointer Mem, vla_simd_type V>
    static raze_always_inline void deferred_call(auto const& opts, Mem it, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Elem = vla_value_type_t<V>;
        constexpr auto isa = target_isa();
        constexpr bool is_safe = Options::contains(safe);
        auto* mem = __RAZE_ALGORITHM_NS::to_address(it);
        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            if constexpr (Mask::has_alternative) {
                const V merged = select_<isa, Elem>(arch_tag<isa>, x, vla_cast_alt<V>(condition.alternative()), condition.mask());
                if constexpr (Options::contains(aligned)) store_(arch_tag<isa>, mem, merged, aligned_policy{});
                else store_(arch_tag<isa>, mem, merged);
            }
            else {
                if constexpr (Options::contains(aligned)) store_<isa, Elem, is_safe>(arch_tag<isa>, mem, condition.mask(), x, aligned_policy{});
                else store_<isa, Elem, is_safe>(arch_tag<isa>, mem, condition.mask(), x);
            }
        }
        else {
            if constexpr (Options::contains(aligned)) store_(arch_tag<isa>, mem, x, aligned_policy{});
            else store_(arch_tag<isa>, mem, x);
        }
    }

    template <any_iterator_or_pointer Mem, simd_type V>
    static raze_always_inline auto deferred_call(auto const& opts, Mem it, const V& x) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename V::value_type;
        using Abi = typename V::abi_type;

        constexpr auto is_safe = Options::contains(safe);
		auto mem = __RAZE_ALGORITHM_NS::to_address(it);

        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            const auto& mask = condition.mask();

            if constexpr (Mask::has_alternative)
                meta::for_each([&mem] <class Chunk, class MaskChunk, class SourceChunk> (
                    const Chunk& chunk, const MaskChunk& mchunk, const SourceChunk& src_chunk) raze_always_inline_lambda
                {
                    if constexpr (Options::contains(aligned)) store_(arch_tag<Abi::isa>, mem, select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk),
                        ustorage(src_chunk), ustorage(mchunk)), aligned_policy{});
                    else store_(arch_tag<Abi::isa>, mem, select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk),
                        ustorage(src_chunk), ustorage(mchunk)));

                    algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                }, x, mask, condition.alternative());
            else
                meta::for_each([&mem] <class Chunk, class MaskChunk> (
                    const Chunk& chunk, const MaskChunk& mchunk) raze_always_inline_lambda
                {
                    if constexpr (Options::contains(aligned)) store_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(chunk), aligned_policy{});
                    else store_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(chunk));

                    algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                }, x, mask);
        }
        else {
            meta::for_each([&mem] <class Chunk> (const Chunk& chunk) raze_always_inline_lambda {
                if constexpr (Options::contains(aligned)) store_(arch_tag<Abi::isa>, mem, ustorage(chunk), aligned_policy{});
                else store_(arch_tag<Abi::isa>, mem, ustorage(chunk));

                algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
            }, x);
        }
    }
};

/**
 * @ingroup raze_vx_memory
 * @memberof raze::vx
 * @hideinitializer
 * @brief Stores a SIMD vector to memory.
 *
 * Writes the elements of `x` to the memory location starting at `it`.
 *
 * ### Declarations
 * ```cpp
 * template <any_iterator_or_pointer Mem, simd_type V>
 * void operator()(Mem it, const V& x) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `Mem` — The output iterator or pointer type.
 * - `V` — The source SIMD type. Defines the lane count, element type, and ABI.
 *
 * ### Parameters
 * - `it` — The destination iterator or pointer.
 * - `x` — The source SIMD vector.
 *
 * ### Options
 * - `raze::vx::aligned` — Uses aligned memory store instructions. The pointer must satisfy the alignment
 *   requirements of `V`.
 * - `raze::vx::safe` — Guarantees that unselected memory lanes are entirely untouched (no reads or writes).
 *   Without this option, unselected lanes remain value-unchanged, but the memory may still be accessed
 *   (touched), which can cause faults if the memory is unmapped.
 *
 * ### Mask semantics
 * Supports the standard forms described in @ref mask_semantics :
 * - **Maskz (`[m]`)**: Writes `x[i]` to memory only if `m[i]` is `true`. Unselected elements in memory remain value-unchanged.
 * - **Merge (`[m, src]`)**: Writes `x[i]` to memory if `m[i]` is `true`, otherwise writes `src[i]`.
 *
 * ### Return value
 * (none)
*/
constexpr inline auto store = options::functor<configurable_store_t>;

__RAZE_VX_NAMESPACE_END
#endif
