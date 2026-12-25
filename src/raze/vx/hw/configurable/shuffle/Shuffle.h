#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SHUFFLE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CONFIGURABLE_SHUFFLE_SHUFFLE_H_
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/Functor.h>
#include <raze/vx/Abi.h>

#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#if defined(raze_processor_arm_64)
#  if RAZE_HAS_NEON_SUPPORT
#    include <src/raze/vx/hw/arm/neon/shuffle/Shuffle.h>
#  endif
#  if __RAZE_CUR_HAS_SVE
#    include <src/raze/vx/hw/arm/sve/shuffle/Shuffle.h>
#  endif
#elif defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#  include <src/raze/vx/hw/ppc/shuffle/Shuffle.h>
#elif defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT
#  include <src/raze/vx/hw/riscv/shuffle/Shuffle.h>
#elif defined(raze_processor_wasm) && RAZE_HAS_WASM_SIMD128_SUPPORT
#  include <src/raze/vx/hw/wasm/shuffle/Shuffle.h>
#elif defined(raze_processor_x86)
#  include <src/raze/vx/hw/x86/shuffle/Shuffle.h>
#endif


__RAZE_VX_NAMESPACE_BEGIN

template <class Options>
struct configurable_shuffle_t: options::conditional_callable<configurable_shuffle_t, Options> {
    template <class A, class B>
        requires (::raze::meta::any_expr_node_v<A, B> && !::raze::vx::simd_type<A> && !::raze::vx::simd_type<B>)
    raze_nodiscard raze_always_inline constexpr auto operator()(const A& x, const B& idx) const noexcept {
        return ::raze::meta::make_expr<::raze::meta::expr_ops::shuffle_op>(x, idx);
    }
    template <class Pattern>
    raze_nodiscard raze_always_inline pattern_vector_t<Pattern> operator()(
        const pattern_vector_t<Pattern>& x, Pattern p) const noexcept
    {
        return options::dispatch_call(*this, x, p);
    }

    template <simd_type V, index_simd_type Index>
    raze_nodiscard raze_always_inline V operator()(const V& x, const Index& idx) const noexcept
        requires(index_type_for<Index, V>) 
    {
        return options::dispatch_call(*this, x, idx);
    }

    template <class Pattern>
    static raze_always_inline auto deferred_call(auto,
        const pattern_vector_t<Pattern>& x, Pattern p) noexcept
    {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return shuffle_(arch_tag<abi_t<pattern_vector_t<Pattern>>::isa>, x, p);
    }

    template <simd_type V, index_simd_type Index>
    static raze_always_inline auto deferred_call(auto, const V& x, const Index& idx) noexcept {
        static_assert(!options::complete_mask<options::fetch_t<options::condition_key, Options>>, "Not supported. ");
        return shuffle_(arch_tag<abi_t<V>::isa>, x, idx);
    }
};

/**
 * @ingroup raze_vx_shuffle
 * @razeheader{raze/vx/Algorithm.h}
 * @memberof raze::vx
 * @hideinitializer
 * @brief Permutes the elements of a SIMD vector.
 *
 * Rearranges the lanes of `x` according to a compile-time `shuffle_pattern` or a runtime
 * unsigned index vector.
 *
 * ### Declarations
 * ```cpp
 * // (1) Compile-time pattern
 * template <class Pattern>
 * pattern_vector_t<Pattern> operator()(const pattern_vector_t<Pattern>& x, Pattern p) const noexcept;
 *
 * // (2) Runtime indices
 * template <simd_type V, index_simd_type Index>
 * V operator()(const V& x, const Index& idx) const noexcept;
 * ```
 *
 * ### Template parameters
 * - `Pattern` — A `shuffle_pattern` type defining the permutation.
 * - `V` — The target SIMD type (for runtime indices).
 * - `Index` — An unsigned integer SIMD type containing the runtime indices.
 *
 * ### Parameters
 * - `x` — The input vector to permute.
 * - `p` — The compile-time pattern object.
 * - `idx` — The runtime index vector. Each lane must contain a valid index within `[0, V::size())`.
 *
 * ### Constraints
 * - For overload (2): `index_type_for<Index, V>` (`Index::value_type` is unsigned, `Index::size() == V::size()`,
 *   and `sizeof(typename Index::value_type) == sizeof(typename V::value_type)`).
 *
 * ### Mask semantics
 * **Not supported.**
 *
 * ### Return value
 * A vector of type `pattern_vector_t<Pattern>` (overload 1) or `V` (overload 2) containing the permuted elements.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <raze/vx/Algorithm.h>
 *
 * int main() {
 *     using V = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
 *     using Index = raze::vx::simd<raze::u32, raze::vx::fixed_abi<4>>;
 *
 *     const V x{10, 20, 30, 40};
 *     const Index idx{2, 2, 0, 3};
 *
 *     std::cout << "pattern: " << raze::vx::shuffle(x, raze::vx::make_pattern<V, 3, 1, 2, 0>{}) << '\n';
 *     std::cout << "runtime: " << raze::vx::shuffle(x, idx) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * pattern: [40, 20, 30, 10]
 * runtime: [30, 30, 10, 40]
 * ```
 *
 * ### See also
 * - `raze::vx::shuffle_pattern`
 * - `raze::vx::make_pattern`
 * - `raze::vx::reverse`
 * - `raze::vx::splat`
 * - `raze::vx::swap_adjacent`
*/
constexpr inline auto shuffle = options::functor<configurable_shuffle_t>;

__RAZE_VX_NAMESPACE_END
#endif
