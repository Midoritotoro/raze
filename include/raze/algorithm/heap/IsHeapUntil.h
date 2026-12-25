#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_HEAP_ISHEAPUNTIL_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ISHEAPUNTIL_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_HEAP_ISHEAPUNTIL_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/vx/hw/configurable/bitwise/Or.h>
#include <src/raze/vx/hw/configurable/mask/AnyOf.h>
#include <src/raze/vx/hw/configurable/mask/FindFirstSet.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/shuffle/Shuffle.h>
#include <raze/options/Options.h>
#include <utility>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct is_heap_until_t : Traits, dispatchable<is_heap_until_t<Traits>> {
	template <source Source, class Comp, class Projection>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using difference_type = std::iter_difference_t<unchecked_iterator_type>;

		using value_type = std::iter_value_t<unchecked_iterator_type>;
		using vector_value_type = value_type;

		static consteval bool vectorizable() noexcept {
			return contiguous_source<source_type>
				&& !traits::is_iterator_volatile_v<iterator_type>
				&& vectorizable_projection<Projection, unchecked_iterator_type>
				&& vectorizable_binary_predicate<Comp, projected_simd_t<unchecked_iterator_type, Projection>>;
		}

		template <class Tag, sizetype Half>
		static consteval auto make_dup_half_pattern() noexcept {
			constexpr sizetype W = Tag::size();
			return [] <sizetype... Is> (std::index_sequence<Is...>) consteval {
				return vx::shuffle_pattern<Tag, (Half * (W / 2) + Is / 2)...>{};
			}(std::make_index_sequence<W>{});
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _first;
		raze_no_unique_address unchecked_sentinel_type _sent;
		unchecked_iterator_type _result;
		raze_no_unique_address Comp _comp;
		raze_no_unique_address Projection _proj;

		constexpr explicit kernel(Source&& src, Comp comp, Projection proj)
			: _source(std::forward<Source>(src)),
			  _first(_source.ubegin()),
			  _sent(_source.uend()),
			  _result(_first),
			  _comp(std::move(comp)),
			  _proj(std::move(proj))
		{}

		raze_always_inline constexpr void operator()() {
			auto last = algorithm::next_iter(_first, _sent);
			const difference_type n = last - _first;

			difference_type parent = 0;
			for (difference_type child = 1; child < n; ++child) {
				if (algorithm::invoke(_comp, algorithm::invoke(_proj, _first[parent]), algorithm::invoke(_proj, _first[child]))) {
					_result = _first + child;
					return;
				}
				if ((child & 1) == 0) ++parent;
			}

			_result = last;
		}

		template <vectorizable_tag Tag>
		raze_always_inline bool operator()(Tag, sizetype) requires(vx::native<Tag> && (Tag::size() >= 2)) {
			const auto* base = algorithm::to_address(_first);
			const sizetype n = static_cast<sizetype>(algorithm::iter_distance(_first, _sent));
			constexpr sizetype W = Tag::size();
			constexpr auto dup_lo = make_dup_half_pattern<Tag, 0>();
			constexpr auto dup_hi = make_dup_half_pattern<Tag, 1>();

			sizetype p = 0;
			while (2 * p + 2 * W < n) {
				const auto vp = vx::load<Tag>(base + p);
				const auto bad_lo = _comp(_proj(vx::shuffle(vp, dup_lo)), _proj(vx::load<Tag>(base + 2 * p + 1)));
				const auto bad_hi = _comp(_proj(vx::shuffle(vp, dup_hi)), _proj(vx::load<Tag>(base + 2 * p + 1 + W)));
				if (vx::any_of(vx::bit_or(bad_lo, bad_hi))) {
					if (vx::any_of(bad_lo)) _result = _first + (2 * p + 1 + static_cast<sizetype>(vx::find_first_set[vx::not_null](bad_lo)));
					else _result = _first + (2 * p + 1 + W + static_cast<sizetype>(vx::find_first_set[vx::not_null](bad_hi)));
					return false;
				}
				p += W;
			}

			sizetype parent = p;
			for (sizetype child = 2 * p + 1; child < n; ++child) {
				if (algorithm::invoke(_comp, algorithm::invoke(_proj, base[parent]), algorithm::invoke(_proj, base[child]))) {
					_result = _first + child;
					return false;
				}
				if ((child & 1) == 0) ++parent;
			}

			_result = _first + n;
			return false;
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto total = _source.size();
			return total > 2 * sizeof(value_type) ? total / 2 : sizetype(0);
		}

		raze_nodiscard constexpr raze_always_inline iterator_type result() {
			return _source.wrap(std::move(_result));
		}
	};

	template <std::random_access_iterator It, std::sentinel_for<It> Sent,
		class Comp = std::less<>, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline It
	operator()(It first, Sent last, Comp comp = {}, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<Comp, std::projected<It, Proj>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			traits::fwd_fn(comp), traits::fwd_fn(proj));
	}

	template <std::ranges::random_access_range R,
		class Comp = std::less<>, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
	operator()(R&& r, Comp comp = {}, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<Comp,
			std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			traits::fwd_fn(comp), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_heap
 * @razeheader{raze/algorithm/heap/IsHeapUntil.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Finds the largest subrange beginning at the start of a range that forms a max-heap.
 *
 * 1) Examines `[first, last)` and returns the upper bound of the largest prefix `[first, i)` that
 *    satisfies the max-heap property with respect to `comp` and `proj`.
 *
 * 2) Same as (1), but uses `r` as the source range, as if by:
 *    `is_heap_until(std::ranges::begin(r), std::ranges::end(r), comp, proj)`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::random_access_iterator It, std::sentinel_for<It> Sent,
 *           class Comp = std::less<>, class Proj = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It, Proj>>)
 * constexpr It
 * is_heap_until( It first, Sent last, Comp comp = {}, Proj proj = {} );
 *
 * // (2) Range overload
 * template< std::ranges::random_access_range R,
 *           class Comp = std::less<>, class Proj = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<std::ranges::iterator_t<R>, Proj>>)
 * constexpr std::ranges::borrowed_iterator_t<R>
 * is_heap_until( R&& r, Comp comp = {}, Proj proj = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - the random-access range to examine
 * - `r`             - the random-access range to examine
 * - `comp`          - strict weak ordering comparator (defaults to `std::less<>`)
 * - `proj`          - projection applied to elements (defaults to `std::identity`)
 *
 * ### Return value
 * Iterator to the first element violating the heap property, or an iterator equal to `last`.
 *
 * ### Complexity
 * Linear: at most `max(N - 1, 0)` comparisons.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/heap/IsHeapUntil.h>
 *
 * int main() {
 *     const std::vector<int> v{9, 5, 4, 1, 1, 3, 2, 6};
 *     auto it = raze::algorithm::is_heap_until(v);
 *     std::cout << "Heap prefix length: " << (it - v.begin()) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * Heap prefix length: 7
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::is_heap`
 * - `raze::algorithm::make_heap`
 */
constexpr inline auto is_heap_until = options::function_with_traits<is_heap_until_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ISHEAPUNTIL_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/heap/IsHeapUntil.h>
#  define RAZE_ALGO_TPL    is_heap_until_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_ISHEAPUNTIL_H_ 1
#endif
