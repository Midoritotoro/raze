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
#include <src/raze/vx/hw/cpu/Merge.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/memory/Store.h>
#    include <src/raze/vx/hw/arm/neon/memory/MaskStore.h>
#    include <src/raze/vx/hw/arm/neon/merge/Select.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/memory/Store.h>
#    include <src/raze/vx/hw/arm/sve/memory/MaskStore.h>
#    include <src/raze/vx/hw/arm/sve/merge/Select.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/memory/Store.h>
#  include <src/raze/vx/hw/ppc/memory/MaskStore.h>
#  include <src/raze/vx/hw/ppc/merge/Select.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/memory/Store.h>
#  include <src/raze/vx/hw/riscv/memory/MaskStore.h>
#  include <src/raze/vx/hw/riscv/merge/Select.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/memory/Store.h>
#  include <src/raze/vx/hw/wasm/memory/MaskStore.h>
#  include <src/raze/vx/hw/wasm/merge/Select.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/memory/Store.h>
#  include <src/raze/vx/hw/x86/memory/MaskStore.h>
#  include <src/raze/vx/hw/x86/merge/Select.h>
#endif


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
        auto* mem = algorithm::to_address(it);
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
		auto mem = algorithm::to_address(it);

        if constexpr (options::complete_mask<Mask>) {
            const auto& condition = opts[options::condition_key];
            const auto& mask = condition.mask();

            if constexpr (Mask::has_alternative)
                meta::for_each_index([&mem] <class Idx, class Chunk, class MaskChunk, class SourceChunk> (
                    Idx, const Chunk& chunk, const MaskChunk& mchunk, const SourceChunk& src_chunk) raze_always_inline_lambda
                {
                    if constexpr (Options::contains(aligned)) store_(arch_tag<Abi::isa>, mem, select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk),
                        ustorage(src_chunk), ustorage(mchunk)), aligned_policy{});
                    else store_(arch_tag<Abi::isa>, mem, select_<Abi::isa, Value>(arch_tag<Abi::isa>, ustorage(chunk),
                        ustorage(src_chunk), ustorage(mchunk)));

                    if constexpr (Idx::value + 1 < meta::size_v<V>)
                        algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                }, x, mask, condition.alternative());
            else
                meta::for_each_index([&mem] <class Idx, class Chunk, class MaskChunk> (
                    Idx, const Chunk& chunk, const MaskChunk& mchunk) raze_always_inline_lambda
                {
                    if constexpr (Options::contains(aligned)) store_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(chunk), aligned_policy{});
                    else store_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(chunk));

                    if constexpr (Idx::value + 1 < meta::size_v<V>)
                        algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                }, x, mask);
        }
        else {
            meta::for_each_index([&mem] <class Idx, class Chunk> (Idx, const Chunk& chunk) raze_always_inline_lambda {
                if constexpr (Options::contains(aligned)) store_(arch_tag<Abi::isa>, mem, ustorage(chunk), aligned_policy{});
                else store_(arch_tag<Abi::isa>, mem, ustorage(chunk));

                if constexpr (Idx::value + 1 < meta::size_v<V>)
                    algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
            }, x);
        }
    }
};

/**
 * @ingroup raze_vx_memory
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Stores a SIMD vector to memory.
 *
 * Writes the elements of `x` to the memory location starting at `it`.
 *
 * ### Declarations
 * ```cpp
 * template <any_iterator_or_pointer Mem, class V>
 *     requires (simd_type<V> || vla_simd_type<V>)
 * void operator()(Mem it, const V& x) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `Mem` — The output iterator or pointer type.
 * - `V` — The source SIMD type (or VLA vector type). Defines the lane count, element type, and ABI.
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
 * Supports the vector mask forms described in @ref mask_semantics :
 * - `[m]` — Writes `x[i]` to memory only if `m[i]` is `true`. Unselected elements in memory remain value-unchanged.
 * - `[m, src]` / `[m][src]` — Writes `x[i]` to memory if `m[i]` is `true`, otherwise writes `src[i]`.
 *
 * ### Return value
 * (none)
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * void print_arr(const char* label, const std::array<int, 4>& a) {
 *     std::cout << label << ": ";
 *     for (std::size_t i = 0; i < a.size(); ++i) std::cout << a[i] << (i + 1 < a.size() ? ' ' : '\n');
 * }
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V val{1, 2, 3, 4};
 *     const V src{10, 20, 30, 40};
 *     const auto m = (val > 2); // [false, false, true, true]
 *
 *     alignas(alignof(V)) std::array<int, 4> dst{};
 *     raze::vx::store[raze::vx::aligned](dst.data(), val);
 *     print_arr("aligned", dst);
 *
 *     std::array<int, 4> masked_dst{99, 99, 99, 99};
 *     raze::vx::store[m][raze::vx::safe](masked_dst.data(), val);
 *     print_arr("maskz  ", masked_dst);
 *
 *     std::array<int, 4> merged_dst{};
 *     raze::vx::store[m, src](merged_dst.data(), val);
 *     print_arr("merged ", merged_dst);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * aligned: 1 2 3 4
 * maskz  : 99 99 3 4
 * merged : 10 20 3 4
 * ```
 *
 * ### See also
 * - `raze::vx::load`
 * - `raze::vx::compress_store`
 * - `raze::vx::aligned`
 * - `raze::vx::safe`
 * - @ref mask_semantics
*/
constexpr inline auto store = options::functor<configurable_store_t>;

__RAZE_VX_NAMESPACE_END
#endif
