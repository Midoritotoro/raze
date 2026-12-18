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
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/compact/CompressStore.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/compact/CompressStore.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/compact/CompressStore.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/compact/CompressStore.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/compact/CompressStore.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/compact/CompressStore.h>
#endif

__RAZE_VX_NAMESPACE_BEGIN

struct unsafe_mode {};

/**
 * @ingroup raze_vx_memory
 * @razeheader{raze/vx/Algorithm.h}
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
        auto mem = algorithm::to_address(it);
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
            auto mem = algorithm::to_address(it);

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
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Compresses elements from a SIMD vector into contiguous memory according to an inverse mask.
 *
 * Writes elements of `x` contiguously starting at `it` for every lane where `mask[i]`
 * evaluates to **`false`** (skipping lanes where `mask[i]` is `true`).
 * Supports both fixed-size SIMD vectors (`simd` / `simd_mask`) and variable-length (VLA)
 * vectors and predicates (`vla_simd_type` / `vla_mask_or_pred_type`).
 *
 * ### Declarations
 * ```cpp
 * // (1) Fixed-size SIMD vector
 * template <any_iterator_or_pointer Mem, simd_type T, simd_mask_type M>
 * Mem operator()(Mem it, const T& x, const M& mask) const noexcept;
 *
 * // (2) VLA SIMD vector
 * template <any_iterator_or_pointer Mem, vla_simd_type T, vla_mask_or_pred_type M>
 * Mem operator()(Mem it, const T& x, const M& mask) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `Mem` — The output iterator or pointer type.
 * - `T` — The source SIMD (or VLA SIMD) type. Defines the lane count, element type, and ABI.
 * - `M` — The mask (or VLA predicate) type corresponding to `T`.
 *
 * ### Parameters
 * - `it` — Output iterator/pointer to the start of the destination buffer.
 * - `x` — Source SIMD vector.
 * - `mask` — Selection mask: lanes where `mask[i]` is `false` are written; lanes where `mask[i]` is `true` are skipped.
 *
 * ### Options
 * - `raze::vx::aligned` — Uses aligned memory stores (requires `it` to satisfy vector alignment).
 * - `raze::vx::unsafe` — Enables a faster full-width store. When provided, trailing elements in
 *   `[it + count_set(!mask), it + T::size())` may be overwritten with unspecified values (the destination
 *   buffer must hold at least `T::size()` writable elements). By default, trailing elements are left unchanged.
 *
 * ### Mask semantics
 * **Not supported via `operator[]`.** Supplying a mask option (`[m]`, `[m, src]`) triggers a compile-time
 * `static_assert`; pass the mask as the third function argument instead.
 *
 * ### Return value
 * An iterator/pointer pointing just past the last written element (`it + count_set(!mask)`).
 *
 * ### Example
 * ```cpp
 * #include <array>
 * #include <cstddef>
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *
 *     const V vx{10, 20, 30, 40};
 *     const auto skip = (vx == 20) || (vx == 40); // [false, true, false, true]
 *
 *     std::array<int, 4> out{-1, -1, -1, -1};
 *     const auto* end = raze::vx::compress_store(out.data(), vx, skip);
 *
 *     std::cout << "written: " << (end - out.data()) << '\n';
 *     std::cout << "buffer : ";
 *     for (std::size_t i = 0; i < out.size(); ++i)
 *         std::cout << out[i] << (i + 1 < out.size() ? ' ' : '\n');
 * }
 * ```
 *
 * Possible output:
 * ```text
 * written: 2
 * buffer : 10 30 -1 -1
 * ```
 *
 * ### See also
 * - @ref raze_vx_options
 * - `raze::vx::unsafe`
 * - `raze::vx::aligned`
 * - `raze::vx::store`
*/
constexpr inline auto compress_store = options::functor<configurable_compress_store_t>;

__RAZE_VX_NAMESPACE_END
#endif
