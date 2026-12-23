#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINELEMENT_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MINELEMENT_H_ 1
#endif
#include <src/raze/algorithm/extreme/ExtremeCommon.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct min_element_t : Traits, dispatchable<min_element_t<Traits>> {
    template <source Source, class Comp, class Projection>
    struct kernel : extreme_element_kernel<false, Traits, Source, Comp, Projection> {
        using base_type = extreme_element_kernel<false, Traits, Source, Comp, Projection>;
        constexpr explicit kernel(Source&& source, Comp comp, Projection proj)
            : base_type(std::forward<Source>(source), std::move(comp), std::move(proj)) {}
    };

    template <std::forward_iterator It, std::sentinel_for<It> Sent,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline It
    operator()(It first, Sent last, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
    {
        return this->dispatch(get_source(std::move(first), std::move(last)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <std::ranges::forward_range R,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
    operator()(R&& r, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
    {
        return this->dispatch(get_source(std::forward<R>(r)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }
};

/**
 * @ingroup raze_algo_extreme
 * @razeheader{raze/algorithm/extreme/MinElement.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Finds an iterator to the smallest element in a range.
 *
 * 1) Finds the smallest element in the range `[first, last)` according to the comparator `comp`
 *    after applying the projection `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `min_element(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::forward_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
 * constexpr It
 * min_element( It first, Sent last, Comp comp = {}, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::forward_range R,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
 * constexpr std::ranges::borrowed_iterator_t<R>
 * min_element( R&& r, Comp comp = {}, Projection proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to examine
 * - `r`             - the range of elements to examine
 * - `comp`          - comparison function object returning `true` if the first argument is less than the second (defaults to `std::less<>`)
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * Iterator to the smallest element in `[first, last)` (or `r`). If several elements are equivalent to the
 * smallest element, returns the iterator to the first such element. Returns an iterator comparing equal to
 * `last` (or `std::ranges::end(r)`) if the range is empty.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`):
 * `max(N - 1, 0)` comparisons and projections in the scalar path, or `O(N / W)` vector comparisons
 * in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD tracks per-lane chunk indices in SIMD registers (partitioning large inputs for
 *   narrow element types to avoid index overflow) to recover the exact first-occurrence iterator.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/extreme/MinElement.h>
 *
 * int main() {
 *     const std::vector<int> v{3, 1, -14, 1, 5, -14, 9};
 *
 *     auto it = raze::algorithm::min_element(v);
 *     std::cout << "Min value: " << *it << " at index " << (it - v.begin()) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Min value: -14 at index 2
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::min`
 * - `raze::algorithm::max_element`
 * - `raze::algorithm::minmax_element`
*/
constexpr inline auto min_element = options::function_with_traits<min_element_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MINELEMENT_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/MinElement.h>
#  define RAZE_ALGO_TPL    min_element_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_MINELEMENT_H_ 1
#endif
