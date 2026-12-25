#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_BINARY_SEARCH_UPPERBOUND_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_BINARY_SEARCH_UPPERBOUND_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/ProjectedValue.h>
#include <raze/options/Options.h>
#include <utility>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct upper_bound_t : Traits, dispatchable<upper_bound_t<Traits>> {
	template <source Source, class T, class Comp, class Projection>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;

		using vector_value_type = void;

		static consteval bool vectorizable() noexcept {
			return false;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _first;
		raze_no_unique_address unchecked_sentinel_type _sent;
		const T& _value;
		raze_no_unique_address Comp _comp;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& src, const T& value, Comp comp, Projection proj)
			: _source(std::forward<Source>(src)),
			  _first(_source.ubegin()),
			  _sent(_source.uend()),
			  _value(value),
			  _comp(std::move(comp)),
			  _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			auto len = iter_distance(_first, _sent);
			if constexpr (std::random_access_iterator<unchecked_iterator_type>) {
				while (len > 1) {
					const auto half = len >> 1;
					const auto mid = _first + half;
					len -= half;
					_first = !static_cast<bool>(algorithm::invoke(_comp, _value, algorithm::invoke(_proj, *mid))) ? mid : _first;
				}
				if (len == 1 && !static_cast<bool>(algorithm::invoke(_comp, _value, algorithm::invoke(_proj, *_first)))) ++_first;
			}
			else {
				while (len > 0) {
					const auto half = len >> 1;
					auto mid = algorithm::next_iter(_first, half);
					if (!algorithm::invoke(_comp, _value, algorithm::invoke(_proj, *mid))) {
						_first = algorithm::next_iter(mid);
						len -= half + 1;
					}
					else len = half;
				}
			}
		}

		raze_nodiscard constexpr raze_always_inline iterator_type result() {
			return _source.wrap(std::move(_first));
		}
	};

	template <std::forward_iterator It, std::sentinel_for<It> Sent,
		class Comp = std::less<>, class Proj = std::identity,
		class T = projected_value_t<It, Proj>>
	raze_nodiscard constexpr raze_always_inline It
	operator()(It first, Sent last, const T& value, Comp comp = {}, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<Comp, const T*, std::projected<It, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			value, traits::fwd_fn(comp), traits::fwd_fn(proj));
	}

	template <std::ranges::forward_range R,
		class Comp = std::less<>, class Proj = std::identity,
		class T = projected_value_t<std::ranges::iterator_t<R>, Proj>>
	raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
	operator()(R&& r, const T& value, Comp comp = {}, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<Comp, const T*,
			std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			value, traits::fwd_fn(comp), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_binary_search
 * @razeheader{raze/algorithm/binary_search/UpperBound.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Finds the first element in a partitioned/sorted range that is strictly greater than a given value.
 *
 * 1) Performs a binary search on `[first, last)` to locate the first iterator `i` such that
 *    `bool(std::invoke(comp, value, std::invoke(proj, *i)))` is `true`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `upper_bound(std::ranges::begin(r), std::ranges::end(r), value, comp, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::forward_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Proj = std::identity,
 *           class T = projected_value_t<It, Proj> >
 *   requires(std::indirect_strict_weak_order<Comp, const T*, std::projected<It, Proj>>)
 * constexpr It
 * upper_bound( It first, Sent last, const T& value, Comp comp = {}, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::forward_range R,
 *           class Comp = std::less<>, class Proj = std::identity,
 *           class T = projected_value_t<std::ranges::iterator_t<R>, Proj> >
 *   requires(std::indirect_strict_weak_order<Comp, const T*, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::borrowed_iterator_t<R>
 * upper_bound( R&& r, const T& value, Comp comp = {}, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the sorted (or partitioned with respect to `value`) range to search
 * - `r`             - the sorted range to search
 * - `value`         - value to compare elements against (supports braced-init lists via C++26 P2248)
 * - `comp`          - strict weak ordering comparator (defaults to `std::less<>`)
 * - `proj`          - projection applied to range elements (defaults to `std::identity`)
 *
 * ### Return value
 * Iterator to the first element greater than `value`, or an iterator equal to `last` if none exists.
 *
 * ### Complexity
 * Logarithmic: at most `log2(N) + 1` comparisons (and `O(N)` iterator increments for non-random-access iterators).
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/binary_search/UpperBound.h>
 *
 * int main() {
 *     const std::vector<int> v{1, 2, 4, 4, 5, 7};
 *     auto it = raze::algorithm::upper_bound(v, 4);
 *     std::cout << "Index: " << (it - v.begin()) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Index: 4
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::lower_bound`
 * - `raze::algorithm::equal_range`
 * - `raze::algorithm::binary_search`
 */
constexpr inline auto upper_bound = options::function_with_traits<upper_bound_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
