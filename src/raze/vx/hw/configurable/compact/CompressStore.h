#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPACT_COMPRESSSTORE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_COMPACT_COMPRESSSTORE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <src/raze/vx/Concepts.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/configurable/memory/AlignedOption.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Compact.h>
#include <src/raze/vx/hw/arm/neon/compact/CompressStore.h>
#include <src/raze/vx/hw/arm/sve/compact/CompressStore.h>
#include <src/raze/vx/hw/ppc/compact/CompressStore.h>
#include <src/raze/vx/hw/riscv/compact/CompressStore.h>
#include <src/raze/vx/hw/wasm/compact/CompressStore.h>
#include <src/raze/vx/hw/x86/compact/CompressStore.h>

__RAZE_VX_NAMESPACE_BEGIN

struct unsafe_mode {};

/**
 * @ingroup raze_vx_memory
 * @memberof raze::vx
 * @hideinitializer
 * @brief Option for `compress_store` allowing full-width SIMD stores past the compressed tail.
 *
 * When `[raze::vx::unsafe]` is applied, `compress_store` writes a full SIMD vector at `it`
 * without masking out trailing lanes, leaving `[it + count_set(!mask), it + V::size())`
 * with unspecified values. The destination buffer must have at least `V::size()` writable elements.
 * @see compress_store
*/
constexpr inline auto unsafe = options::flag(unsafe_mode{});
struct unsafe_option : options::exact_option<unsafe> {};

template <class Options>
struct configurable_compress_store_t : options::conditional_callable<configurable_compress_store_t, Options, aligned_option, unsafe_option> {
    template <any_iterator_or_pointer Mem, vla_simd_type T, vla_mask_or_pred_type M>
    raze_always_inline Mem operator()(Mem it, const T& x, const M& mask) const noexcept {
        return options::dispatch_call(*this, it, x, mask);
    }

    template <any_iterator_or_pointer Mem, vla_simd_type T, vla_mask_or_pred_type M>
    static raze_always_inline Mem deferred_call([[maybe_unused]] auto opts, Mem it, const T& x, const M& mask) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        static_assert(!options::complete_mask<Mask>,
            "compress_store does not support masks passed via options. "
            "The mask must be supplied as the last function argument.");
        auto mem = __RAZE_ALGORITHM_NS::to_address(it);
        constexpr auto isa = target_isa();
        constexpr bool is_unsafe = Options::contains(unsafe);
        using Elem = vla_value_type_t<T>;
        if constexpr (Options::contains(aligned))
            mem = reinterpret_cast<decltype(mem)>(compress_store_<isa, Elem, is_unsafe>(arch_tag<isa>, mem, x, mask, aligned_policy{}));
        else
            mem = reinterpret_cast<decltype(mem)>(compress_store_<isa, Elem, is_unsafe>(arch_tag<isa>, mem, x, mask));
        traits::seek_iter(it, mem);
        return it;
    }

    template <any_iterator_or_pointer Mem, simd_type T, simd_mask_type M>
    raze_always_inline Mem operator()(Mem it, const T& x, const M& mask) const noexcept {
        return options::dispatch_call(*this, it, x, mask);
    }

    template <any_iterator_or_pointer Mem, simd_type T, simd_mask_type M>
    static raze_always_inline Mem deferred_call([[maybe_unused]] auto opts, Mem it, const T& x, const M& mask) noexcept {
        using Mask = options::fetch_t<options::condition_key, Options>;
        using Value = typename T::value_type;
        using Abi = typename T::abi_type;

        static_assert(!options::complete_mask<Mask>,
            "compress_store does not support masks passed via options. "
            "The mask must be supplied as the last function argument.");

        constexpr auto is_unsafe = Options::contains(unsafe);

        bool first_chunk = true;

        meta::for_each([&] (const auto& chunk, const auto& mask_chunk) raze_always_inline_lambda {
            auto mem = __RAZE_ALGORITHM_NS::to_address(it);

            if constexpr (Options::contains(aligned)) {
                if constexpr (meta::size_v<T> == 1) {
                    mem = reinterpret_cast<decltype(mem)>(compress_store_<Abi::isa, Value, is_unsafe>(arch_tag<Abi::isa>, mem, ustorage(chunk), ustorage(mask_chunk), aligned_policy{}));
                }
                else if (first_chunk) {
                    first_chunk = false;
                    mem = reinterpret_cast<decltype(mem)>(compress_store_<Abi::isa, Value, is_unsafe>(arch_tag<Abi::isa>, mem, ustorage(chunk), ustorage(mask_chunk), aligned_policy{}));
                }
                else {
                    mem = reinterpret_cast<decltype(mem)>(compress_store_<Abi::isa, Value, is_unsafe>(arch_tag<Abi::isa>, mem, ustorage(chunk), ustorage(mask_chunk)));
                }
            }
            else {
                mem = reinterpret_cast<decltype(mem)>(compress_store_<Abi::isa, Value, is_unsafe>(arch_tag<Abi::isa>, mem, ustorage(chunk), ustorage(mask_chunk)));
            }

            traits::seek_iter(it, mem);
        }, x, mask);

        return it;
    }
};

/**
 * @ingroup raze_vx_memory
 * @memberof raze::vx
 * @hideinitializer
 * @brief Compresses elements from a SIMD vector into contiguous memory according to a mask.
 *
 * Writes elements of `x` to the memory location starting at `it` for every lane where `mask[i]` 
 * evaluates to `false`. The target memory must be large enough to hold the compressed elements.
 *
 * ### Options
 * - `raze::vx::unsafe` — Enables a faster store operation. When provided, the trailing memory 
 *   region `[it + count_set(!mask), it + V::size())` is filled with garbage. 
 *   By default, these trailing elements are left unchanged.
 * - `raze::vx::aligned` — Uses aligned memory stores.
 *
 * ### Declarations
 * ```cpp
 * template <any_iterator_or_pointer Mem, simd_type T, simd_mask_type M>
 * Mem operator()(Mem it, const T& x, const M& mask) const noexcept;
 * ```
 *
 * ### Template Parameters
 * - `Mem` — The output iterator or pointer type.
 * - `T` — The source SIMD type. Defines the lane count, element type, and ABI.
 * - `M` — The mask type corresponding to `T`.
 *
 * ### Parameters
 * - `it` — The output iterator/pointer to the start of the destination buffer.
 * - `x` — The source SIMD vector.
 * - `mask` — The mask determining which elements to write. Elements where `mask[i]` is `false` are written.
 *
 * ### Mask semantics
 * **Not supported.** The mask is passed as a regular function argument. Modifiers 
 * (`[m]`, `[m, src]`) cannot be applied to `compress_store` via `operator[]`.
 *
 * ### Return value
 * An iterator/pointer pointing past the last written element (`it + count_set(!mask)`).
*/
constexpr inline auto compress_store = options::functor<configurable_compress_store_t>;

__RAZE_VX_NAMESPACE_END
#endif
