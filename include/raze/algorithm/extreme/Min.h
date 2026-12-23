#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MIN_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MIN_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_EXTREME_MIN_H_ 1
#endif
#include <src/raze/algorithm/extreme/ExtremeCommon.h>
#include <initializer_list>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct min_t : Traits, dispatchable<min_t<Traits>> {
    template <source Source, class Comp, class Projection>
    struct kernel : extreme_val_kernel<false, Traits, Source, Comp, Projection> {
        using base_type = extreme_val_kernel<false, Traits, Source, Comp, Projection>;
        constexpr explicit kernel(Source&& source, Comp comp, Projection proj)
            : base_type(std::forward<Source>(source), std::move(comp), std::move(proj)) {}
    };

    template <std::input_iterator It, std::sentinel_for<It> Sent,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::iter_value_t<It>>
    operator()(It first, Sent last, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
    {
        return this->dispatch(get_source(std::move(first), std::move(last)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <std::ranges::input_range R,
        class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<std::ranges::range_value_t<R>>
    operator()(R&& r, Comp comp = {}, Projection proj = {}) const
        requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
    {
        return this->dispatch(get_source(std::forward<R>(r)),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }

    template <class T, class Comp = std::less<>, class Projection = std::identity>
    raze_nodiscard constexpr raze_always_inline std::optional<T>
    operator()(std::initializer_list<T> ilist, Comp comp = {}, Projection proj = {}) const
        requires(std::indirect_strict_weak_order<Comp, std::projected<const T*, Projection>>)
    {
        return this->dispatch(get_source(ilist.begin(), ilist.end()),
            traits::fwd_fn(comp), traits::fwd_fn(proj));
    }
};

/**
 * @ingroup raze_algo_extreme
 * @razeheader{raze/algorithm/extreme/Min.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Returns the smallest element in a range.
 *
 * 1) Finds the smallest element in the range `[first, last)` according to the comparator `comp`
 *    after applying the projection `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `min(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * 3) Same as (1), operating on `std::initializer_list<T>`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Projection>>)
 * constexpr std::optional<std::iter_value_t<It>>
 * min( It first, Sent last, Comp comp = {}, Projection proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           class Comp = std::less<>, class Projection = std::identity >
 *   requires(!std::same_as<std::remove_cvref_t<R>, std::initializer_list<std::ranges::range_value_t<R>>> &&
 *            std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Projection>>)
 * constexpr std::optional<std::ranges::range_value_t<R>>
 * min( R&& r, Comp comp = {}, Projection proj = {} );
 *
 * // (3) Initializer-list overload
 * template< class T, class Comp = std::less<>, class Projection = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<const T*, Projection>>)
 * constexpr std::optional<T>
 * min( std::initializer_list<T> ilist, Comp comp = {}, Projection proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the range of elements to examine
 * - `r`             - the range of elements to examine
 * - `ilist`         - initializer list with the values to compare
 * - `comp`          - comparison function object returning `true` if the first argument is less than the second (defaults to `std::less<>`)
 * - `proj`          - projection to apply to the elements (defaults to `std::identity`)
 *
 * ### Return value
 * A `std::optional` holding a copy of the smallest element in the range, or `std::nullopt` if the range is empty.
 * If several elements are equivalent to the smallest element, returns a copy of the first such element.
 *
 * ### Complexity
 * Linear in `N = std::ranges::distance(first, last)` (or `std::ranges::distance(r)`):
 * `max(N - 1, 0)` comparisons in the scalar path, or `O(N / W)` vector comparisons in the explicit SIMD path.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 * - **Defaults:** `raze::options::unroll<4>`.
 * - **`raze::options::aligned<N>`:** Declares alignment for the contiguous range (1 range).
 * - **Auto-vectorization:** Provides an `autovec` kernel (see @ref autovec_behavior).
 *
 * ### Notes
 * - Explicit `raze::vx` SIMD uses hardware `vertical_min`/`horizontal_min` for standard comparators
 *   (`std::less`/`std::greater`) with identity projection, and vector `vx::fold` for custom vectorizable
 *   comparators or projections.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/extreme/Min.h>
 *
 * int main() {
 *     const std::vector<int> v{3, 1, -14, 1, 5, 9};
 *
 *     if (auto m = raze::algorithm::min(v))
 *         std::cout << "Min: " << *m << '\n';
 *
 *     std::cout << "Init list min: " << *raze::algorithm::min({7, 2, -5, 4}) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Min: -14
 * Init list min: -5
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::max`
 * - `raze::algorithm::minmax`
 * - `raze::algorithm::min_element`
*/
constexpr inline auto min = options::function_with_traits<min_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_MIN_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/extreme/Min.h>
#  define RAZE_ALGO_TPL    min_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_MIN_H_ 1
#endif
