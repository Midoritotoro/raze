#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SET_SETINTERSECTION_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_SETINTERSECTION_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SET_SETINTERSECTION_H_ 1
#endif
#include <src/raze/algorithm/set/SetCommon.h>
#include <raze/options/Options.h>
#include <algorithm>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct set_intersection_t : Traits, dispatchable<set_intersection_t<Traits>> {
	template <source Source1, source Source2, destination Destination, class Comp, class Proj1, class Proj2>
	struct kernel {
		using source1_type = std::remove_cvref_t<Source1>;
		using source2_type = std::remove_cvref_t<Source2>;
		using dest_type = std::remove_cvref_t<Destination>;

		using iterator1_type = typename source1_type::iterator_type;
		using iterator2_type = typename source2_type::iterator_type;
		using out_iterator_type = typename dest_type::iterator_type;

		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
		using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;
		using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;
		using unchecked_out_iterator_type = typename dest_type::unchecked_iterator_type;

		using value_type = std::iter_value_t<unchecked_iterator1_type>;
		using vector_value_type = value_type;
		static constexpr bool is_greater = is_greater_comparator<Comp, value_type>;

		static consteval bool vectorizable() noexcept {
			return set_vectorizable_inputs<source1_type, source2_type, Comp, Proj1, Proj2>()
				&& contiguous_destination<dest_type>
				&& !traits::is_iterator_volatile_v<out_iterator_type>
				&& std::same_as<value_type, destination_value_t<dest_type>>;
		}

		raze_no_unique_address source1_type _source1;
		raze_no_unique_address source2_type _source2;
		raze_no_unique_address dest_type _dest;
		unchecked_iterator1_type _in1;
		raze_no_unique_address unchecked_sentinel1_type _sent1;
		unchecked_iterator2_type _in2;
		raze_no_unique_address unchecked_sentinel2_type _sent2;
		unchecked_out_iterator_type _out;
		raze_no_unique_address Comp _comp;
		raze_no_unique_address Proj1 _proj1;
		raze_no_unique_address Proj2 _proj2;

		constexpr explicit kernel(Source1&& s1, Source2&& s2, Destination&& dst,
			Comp comp, Proj1 proj1, Proj2 proj2)
			: _source1(std::forward<Source1>(s1)),
			  _source2(std::forward<Source2>(s2)),
			  _dest(std::forward<Destination>(dst)),
			  _in1(_source1.ubegin()),
			  _sent1(_source1.uend()),
			  _in2(_source2.ubegin()),
			  _sent2(_source2.uend()),
			  _out(_dest.ubegin()),
			  _comp(std::move(comp)),
			  _proj1(std::move(proj1)),
			  _proj2(std::move(proj2))
		{}

		raze_always_inline constexpr void operator()() {
			while (_in1 != _sent1 && _in2 != _sent2) {
				if (algorithm::invoke(_comp, algorithm::invoke(_proj1, *_in1), algorithm::invoke(_proj2, *_in2))) ++_in1;
				else if (algorithm::invoke(_comp, algorithm::invoke(_proj2, *_in2), algorithm::invoke(_proj1, *_in1))) ++_in2;
				else {
					*_out = *_in1;
					++_in1;
					++_in2;
					++_out;
				}
			}

			std::ranges::advance(_in1, _sent1);
			std::ranges::advance(_in2, _sent2);
		}

		template <vectorizable_tag Tag>
		raze_always_inline void operator()(Tag, sizetype) requires(vx::native<Tag>) {
			using WorkTag = set_allpairs_tag_t<Tag>;
			constexpr sizetype W = WorkTag::size();
			const auto* p1 = algorithm::to_address(_in1);
			const auto* e1 = p1 + static_cast<sizetype>(algorithm::iter_distance(_in1, _sent1));
			const auto* p2 = algorithm::to_address(_in2);
			const auto* e2 = p2 + static_cast<sizetype>(algorithm::iter_distance(_in2, _sent2));
			auto* out = algorithm::to_address(_out);
			sizetype dup_cooldown = 0;

			while (static_cast<sizetype>(e1 - p1) > W && static_cast<sizetype>(e2 - p2) > W) {
				if (set_cmp_lt<is_greater>(p1[W - 1], *p2)) { set_gallop_skip<is_greater>(p1, e1, *p2, W); continue; }
				if (set_cmp_lt<is_greater>(p2[W - 1], *p1)) { set_gallop_skip<is_greater>(p2, e2, *p1, W); continue; }
				if constexpr (sizeof(value_type) >= 2) {
					if (dup_cooldown == 0) {
						const auto va = vx::load<WorkTag>(p1);
						const auto vb = vx::load<WorkTag>(p2);
						if (set_is_strictly_monotone<is_greater>(p1, va) && set_is_strictly_monotone<is_greater>(p2, vb)) {
							out = vx::compress_store(out, va, vx::bit_not(set_block_in_set(va, vb)));
							const auto a_last = p1[W - 1], b_last = p2[W - 1];
							if (!set_cmp_lt<is_greater>(b_last, a_last)) p1 += W;
							if (!set_cmp_lt<is_greater>(a_last, b_last)) p2 += W;
							continue;
						}
						dup_cooldown = 4;
					}
					else --dup_cooldown;
				}
				set_intersection_scalar_steps<is_greater>(p1, e1, p2, e2, out, dup_cooldown ? 16 : W);
			}

			source1_type::from_ptr(_in1, p1);
			source2_type::from_ptr(_in2, p2);
			dest_type::from_ptr(_out, out);
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto s1 = _source1.size(), s2 = _source2.size();
			return s1 > s2 ? s1 : s2;
		}

		raze_nodiscard constexpr raze_always_inline
		std::ranges::set_intersection_result<iterator1_type, iterator2_type, out_iterator_type> result() {
			return {
				_source1.wrap(std::move(_in1)),
				_source2.wrap(std::move(_in2)),
				_dest.wrap(std::move(_out))
			};
		}
	};

	template <std::input_iterator It1, std::sentinel_for<It1> Sent1,
		std::input_iterator It2, std::sentinel_for<It2> Sent2,
		std::weakly_incrementable Out,
		class Comp = std::less<>, class Proj1 = std::identity, class Proj2 = std::identity>
	constexpr raze_always_inline std::ranges::set_intersection_result<It1, It2, Out>
	operator()(It1 first1, Sent1 last1, It2 first2, Sent2 last2, Out result,
		Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {}) const
			requires(std::mergeable<It1, It2, Out, Comp, Proj1, Proj2>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			get_source(std::move(first2), std::move(last2)),
			get_destination(std::move(result)),
			traits::fwd_fn(comp), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}

	template <std::ranges::input_range R1, std::ranges::input_range R2,
		std::weakly_incrementable Out,
		class Comp = std::less<>, class Proj1 = std::identity, class Proj2 = std::identity>
	constexpr raze_always_inline
	std::ranges::set_intersection_result<std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>, Out>
	operator()(R1&& r1, R2&& r2, Out result, Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {}) const
		requires(std::mergeable<std::ranges::iterator_t<R1>, std::ranges::iterator_t<R2>,
			Out, Comp, Proj1, Proj2>)
	{
		return this->dispatch(get_source(std::forward<R1>(r1)), get_source(std::forward<R2>(r2)),
			get_destination(std::move(result)),
			traits::fwd_fn(comp), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}
};

/**
 * @ingroup raze_algo_set
 * @razeheader{raze/algorithm/set/SetIntersection.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Computes the sorted intersection of two sorted ranges.
 *
 * 1) Writes elements from `[first1, last1)` that also appear in `[first2, last2)` (preserving
 *    minimum multiplicity) into the destination beginning at `result` under `comp`, `proj1`, and `proj2`.
 *
 * 2) Same as (1), but uses `r1` and `r2` as the input ranges.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It1, std::sentinel_for<It1> Sent1,
 *           std::input_iterator It2, std::sentinel_for<It2> Sent2,
 *           std::weakly_incrementable Out,
 *           class Comp = std::less<>,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::mergeable<It1, It2, Out, Comp, Proj1, Proj2>)
 * constexpr std::ranges::set_intersection_result<It1, It2, Out>
 * set_intersection( It1 first1, Sent1 last1, It2 first2, Sent2 last2, Out result,
 *                   Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R1, std::ranges::input_range R2,
 *           std::weakly_incrementable Out,
 *           class Comp = std::less<>,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::mergeable<std::ranges::iterator_t<R1>, std::ranges::iterator_t<R2>,
 *                           Out, Comp, Proj1, Proj2>)
 * constexpr std::ranges::set_intersection_result<std::ranges::borrowed_iterator_t<R1>, std::ranges::borrowed_iterator_t<R2>, Out>
 * set_intersection( R1&& r1, R2&& r2, Out result,
 *                   Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {} );
 * ```
 *
 * ### Parameters
 * - `first1`, `last1` - first sorted input range
 * - `first2`, `last2` - second sorted input range
 * - `r1`, `r2`        - sorted input ranges
 * - `result`          - beginning of the output range
 * - `comp`            - strict weak ordering comparator (defaults to `std::less<>`)
 * - `proj1`, `proj2`  - projections applied to each range (default to `std::identity`)
 *
 * ### Return value
 * A `std::ranges::set_intersection_result` `{in1, in2, out}`.
 *
 * ### Complexity
 * Linear: at most `2 * (N1 + N2) - 1` comparisons.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <iterator>
 * #include <vector>
 * #include <raze/algorithm/set/SetIntersection.h>
 *
 * int main() {
 *     const std::vector<int> a{1, 2, 3, 4}, b{2, 4, 6};
 *     std::vector<int> out;
 *     raze::algorithm::set_intersection(a, b, std::back_inserter(out));
 *     for (int x : out) std::cout << x << ' ';
 *     std::cout << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 2 4
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::set_union`
 * - `raze::algorithm::set_difference`
 * - `raze::algorithm::set_symmetric_difference`
 */
constexpr inline auto set_intersection = options::function_with_traits<set_intersection_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_SETINTERSECTION_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/set/SetIntersection.h>
#  define RAZE_ALGO_TPL    set_intersection_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_SETINTERSECTION_H_ 1
#endif
