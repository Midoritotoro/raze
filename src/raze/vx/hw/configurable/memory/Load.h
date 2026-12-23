#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_LOAD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_MEMORY_LOAD_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/memory/AlignedOption.h>
#include <src/raze/algorithm/AdvanceBytes.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/cpu/Memory.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/memory/Load.h>
#    include <src/raze/vx/hw/arm/neon/memory/MaskLoad.h>
#    include <src/raze/vx/hw/arm/neon/memory/MaskzLoad.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/memory/Load.h>
#    include <src/raze/vx/hw/arm/sve/memory/MaskLoad.h>
#    include <src/raze/vx/hw/arm/sve/memory/MaskzLoad.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/memory/Load.h>
#  include <src/raze/vx/hw/ppc/memory/MaskLoad.h>
#  include <src/raze/vx/hw/ppc/memory/MaskzLoad.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/memory/Load.h>
#  include <src/raze/vx/hw/riscv/memory/MaskLoad.h>
#  include <src/raze/vx/hw/riscv/memory/MaskzLoad.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/memory/Load.h>
#  include <src/raze/vx/hw/wasm/memory/MaskLoad.h>
#  include <src/raze/vx/hw/wasm/memory/MaskzLoad.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/memory/Load.h>
#  include <src/raze/vx/hw/x86/memory/MaskLoad.h>
#  include <src/raze/vx/hw/x86/memory/MaskzLoad.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class V>
    requires (simd_type<V> || vla_tag_type<V> || vla_simd_type<V>)
struct configurable_load_t {
    template <class Options>
    struct load : options::conditional_callable<load, Options, aligned_option, safe_option> {
        template <any_iterator_or_pointer Mem>
        raze_nodiscard raze_always_inline auto operator()(Mem it) const noexcept {
            return options::dispatch_call(*this, it);
        }

        template <any_iterator_or_pointer Mem>
        static raze_always_inline auto deferred_call(const auto& opts, Mem it) noexcept {
            using Mask = options::fetch_t<options::condition_key, Options>;
            if constexpr (vla_tag_type<V> || vla_simd_type<V>) {
                using Elem = std::conditional_t<vla_tag_type<V>, typename V::value_type, vla_value_type_t<V>>;
                using RawV = vla_raw_simd_t<Elem, vla_lmul_v<V>>;
                constexpr auto isa = target_isa();
                constexpr bool is_safe = Options::contains(safe);
                auto mem = algorithm::to_address(it);
                if constexpr (options::complete_mask<Mask>) {
                    const auto& condition = opts[options::condition_key];
                    if constexpr (Mask::has_alternative) {
                        if constexpr (Options::contains(aligned))
                            return load_<isa, Elem, is_safe>(arch_tag<isa>, mem, condition.mask(), vla_cast_alt<RawV>(condition.alternative()), aligned_policy{});
                        else
                            return load_<isa, Elem, is_safe>(arch_tag<isa>, mem, condition.mask(), vla_cast_alt<RawV>(condition.alternative()));
                    }
                    else {
                        if constexpr (Options::contains(aligned))
                            return load_<isa, RawV, Elem, is_safe>(arch_tag<isa>, mem, condition.mask(), aligned_policy{});
                        else
                            return load_<isa, RawV, Elem, is_safe>(arch_tag<isa>, mem, condition.mask());
                    }
                }
                else {
                    if constexpr (Options::contains(aligned))
                        return load_<isa, RawV>(arch_tag<isa>, mem, aligned_policy{});
                    else
                        return load_<isa, RawV>(arch_tag<isa>, mem);
                }
            }
            else {
            using Value = typename V::value_type;
            using Abi = typename V::abi_type;

            constexpr auto is_safe = Options::contains(safe);

            V x;
            auto mem = algorithm::to_address(it);

            if constexpr (options::complete_mask<Mask>) {
                const auto& condition = opts[options::condition_key];

                if constexpr (Mask::has_alternative)
                    meta::for_each_index([&mem] <class Idx, class Chunk, class MaskChunk, class SourceChunk> (
                        Idx, Chunk& chunk, const MaskChunk& mchunk, const SourceChunk& src_chunk) raze_always_inline_lambda
                    {
                        if constexpr (Options::contains(aligned))
                            chunk = load_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(src_chunk), aligned_policy{});
                        else
                            chunk = load_<Abi::isa, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), ustorage(src_chunk));

                        if constexpr (Idx::value + 1 < meta::size_v<V>)
                            algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                    }, x, condition.mask(), condition.alternative());
                else
                    meta::for_each_index([&mem] <class Idx, class Chunk, class MaskChunk> (
                        Idx, Chunk& chunk, const MaskChunk& mchunk) raze_always_inline_lambda
                    {
                        if constexpr (Options::contains(aligned))
                            chunk = load_<Abi::isa, typename Chunk::unwrapped_type, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk), aligned_policy{});
                        else
                            chunk = load_<Abi::isa, typename Chunk::unwrapped_type, Value, is_safe>(arch_tag<Abi::isa>, mem, ustorage(mchunk));

                        if constexpr (Idx::value + 1 < meta::size_v<V>)
                            algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                    }, x, condition.mask());
            }
            else {
                meta::for_each_index([&mem] <class Idx, class Chunk> (Idx, Chunk& chunk) raze_always_inline_lambda {
                    if constexpr (Options::contains(aligned)) chunk = load_<Abi::isa, typename Chunk::unwrapped_type>(arch_tag<Abi::isa>, mem, aligned_policy{});
                    else chunk = load_<Abi::isa, typename Chunk::unwrapped_type>(arch_tag<Abi::isa>, mem);

                    if constexpr (Idx::value + 1 < meta::size_v<V>)
                        algorithm::advance_bytes(mem, sizeof(Value) * Chunk::size);
                }, x);
            }

            return x;
            }
        }
    };
};

/**
 * @ingroup raze_vx_memory
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Loads a SIMD vector from memory.
 *
 * Reads `V::size()` elements starting from the provided iterator or pointer and packs them into
 * a vector of type `V`.
 *
 * ### Declarations
 * ```cpp
 * template <class V>
 *     requires (simd_type<V> || vla_tag_type<V> || vla_simd_type<V>)
 * constexpr inline *unspecified* load;
 *
 * // Call operator
 * template <any_iterator_or_pointer Mem>
 * auto operator()(Mem it) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `V` — The target SIMD type (or VLA tag/vector type). Defines the lane count, element type, and ABI.
 * - `Mem` — Contiguous iterator or pointer type to the source elements.
 *
 * ### Parameters
 * - `it` — The source iterator or pointer to the first element to load.
 *
 * ### Options
 * - `raze::vx::aligned` — Uses aligned memory load instructions. The pointer must satisfy the alignment
 *   requirements of `V`.
 * - `raze::vx::safe` — Enables safe masked memory loading, avoiding out-of-bounds memory accesses on
 *   unselected lanes near the end of mapped pages.
 *
 * ### Mask semantics
 * Supports the vector mask forms described in @ref mask_semantics :
 * - `[m]` — Loads `it[i]` where `m[i]` is `true` and zero-fills unselected lanes.
 * - `[m, src]` / `[m][src]` — Loads `it[i]` where `m[i]` is `true` and copies `src[i]` where `m[i]` is `false`.
 *
 * ### Return value
 * A vector of type `V` containing the loaded elements.
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     alignas(alignof(V)) const std::array<int, 4> data{10, 20, 30, 40};
 *     const V src{99, 98, 97, 96};
 *
 *     const auto v = raze::vx::load<V>[raze::vx::aligned](data.data());
 *     const auto m = (v > 20); // [false, false, true, true]
 *
 *     std::cout << "aligned: " << v << '\n';
 *     std::cout << "maskz  : " << raze::vx::load<V>[m][raze::vx::safe](data.data()) << '\n';
 *     std::cout << "merged : " << raze::vx::load<V>[m, src](data.data()) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * aligned: [10, 20, 30, 40]
 * maskz  : [0, 0, 30, 40]
 * merged : [99, 98, 30, 40]
 * ```
 *
 * ### See also
 * - `raze::vx::store`
 * - `raze::vx::aligned`
 * - `raze::vx::safe`
 * - @ref mask_semantics
*/
template <class V>
    requires (simd_type<V> || vla_tag_type<V> || vla_simd_type<V>)
constexpr inline auto load = options::functor<configurable_load_t<V>::template load>;

__RAZE_VX_NAMESPACE_END
#endif
