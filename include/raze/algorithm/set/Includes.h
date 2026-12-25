#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SET_INCLUDES_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_INCLUDES_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SET_INCLUDES_H_ 1
#endif
#include <src/raze/algorithm/set/SetCommon.h>
#include <raze/options/Options.h>
#include <utility>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct includes_t : Traits, dispatchable<includes_t<Traits>> {
	template <source Source1, source Source2, class Comp, class Proj1, class Proj2>
	struct kernel {
		using source1_type = std::remove_cvref_t<Source1>;
		using source2_type = std::remove_cvref_t<Source2>;

		using unchecked_iterator1_type = typename source1_type::unchecked_iterator_type;
		using unchecked_sentinel1_type = typename source1_type::unchecked_sentinel_type;
		using unchecked_iterator2_type = typename source2_type::unchecked_iterator_type;
		using unchecked_sentinel2_type = typename source2_type::unchecked_sentinel_type;

		using value_type = std::iter_value_t<unchecked_iterator1_type>;
		using vector_value_type = value_type;
		static constexpr bool is_greater = is_greater_comparator<Comp, value_type>;

		static consteval bool vectorizable() noexcept {
			return set_vectorizable_inputs<source1_type, source2_type, Comp, Proj1, Proj2>();
		}

		raze_no_unique_address source1_type _source1;
		raze_no_unique_address source2_type _source2;
		unchecked_iterator1_type _in1;
		raze_no_unique_address unchecked_sentinel1_type _sent1;
		unchecked_iterator2_type _in2;
		raze_no_unique_address unchecked_sentinel2_type _sent2;
		raze_no_unique_address Comp _comp;
		raze_no_unique_address Proj1 _proj1;
		raze_no_unique_address Proj2 _proj2;
		bool _result = true;

		constexpr explicit kernel(Source1&& s1, Source2&& s2, Comp comp, Proj1 proj1, Proj2 proj2)
			: _source1(std::forward<Source1>(s1)),
			  _source2(std::forward<Source2>(s2)),
			  _in1(_source1.ubegin()),
			  _sent1(_source1.uend()),
			  _in2(_source2.ubegin()),
			  _sent2(_source2.uend()),
			  _comp(std::move(comp)),
			  _proj1(std::move(proj1)),
			  _proj2(std::move(proj2))
		{}

		raze_always_inline constexpr void operator()() {
			while (_in2 != _sent2) {
				if (_in1 == _sent1 || algorithm::invoke(_comp, algorithm::invoke(_proj2, *_in2), algorithm::invoke(_proj1, *_in1))) {
					_result = false;
					return;
				}
				if (!algorithm::invoke(_comp, algorithm::invoke(_proj1, *_in1), algorithm::invoke(_proj2, *_in2))) ++_in2;
				++_in1;
			}
			_result = true;
		}

		template <vectorizable_tag Tag>
		raze_always_inline bool operator()(Tag, sizetype) requires(vx::native<Tag>) {
			using WorkTag = set_allpairs_tag_t<Tag>;
			constexpr sizetype W = WorkTag::size();
			const auto* p1 = algorithm::to_address(_in1);
			const auto* e1 = p1 + static_cast<sizetype>(algorithm::iter_distance(_in1, _sent1));
			const auto* p2 = algorithm::to_address(_in2);
			const auto* e2 = p2 + static_cast<sizetype>(algorithm::iter_distance(_in2, _sent2));

			while (static_cast<sizetype>(e1 - p1) > W && static_cast<sizetype>(e2 - p2) > W) {
				if (set_cmp_lt<is_greater>(*p2, *p1)) { _result = false; return false; }
				if (set_cmp_lt<is_greater>(p1[W - 1], *p2)) { set_gallop_skip<is_greater>(p1, e1, *p2, W); continue; }
				if constexpr (sizeof(value_type) >= 2) {
					const auto vb = vx::load<WorkTag>(p2);
					if (set_is_strictly_monotone<is_greater>(p2, vb)) {
						typename WorkTag::mask_type matched(false);
						const auto b_last = p2[W - 1];
						bool covered = false;
						while (static_cast<sizetype>(e1 - p1) > W && !set_cmp_lt<is_greater>(b_last, *p1)) {
							const auto va = vx::load<WorkTag>(p1);
							if (!set_is_strictly_monotone<is_greater>(p1, va)) break;
							matched = vx::bit_or(matched, set_block_in_set(vb, va));
							if (!set_cmp_lt<is_greater>(b_last, p1[W - 1])) p1 += W;
							else { covered = true; break; }
						}
						if (covered || p1 == e1 || set_cmp_lt<is_greater>(b_last, *p1)) {
							if (!vx::all_of(matched)) { _result = false; return false; }
							p2 += W;
							continue;
						}
						const auto pref = set_cmp_lt<is_greater>(vb, vx::broadcast<WorkTag>(*p1));
						if (!vx::all_of(vx::bit_or(matched, vx::bit_not(pref)))) { _result = false; return false; }
						p2 += static_cast<sizetype>(vx::count_set(pref));
						if (!set_includes_scalar_steps<is_greater>(p1, e1, p2, e2, W)) { _result = false; return false; }
						continue;
					}
				}
				if (!set_includes_scalar_steps<is_greater>(p1, e1, p2, e2, W)) { _result = false; return false; }
			}

			source1_type::from_ptr(_in1, p1);
			source2_type::from_ptr(_in2, p2);
			return true;
		}

		raze_nodiscard constexpr raze_always_inline auto size() const {
			const auto s1 = _source1.size(), s2 = _source2.size();
			return s1 > s2 ? s1 : s2;
		}

		raze_nodiscard constexpr raze_always_inline bool result() const noexcept {
			return _result;
		}
	};

	template <std::input_iterator It1, std::sentinel_for<It1> Sent1,
		std::input_iterator It2, std::sentinel_for<It2> Sent2,
		class Comp = std::less<>, class Proj1 = std::identity, class Proj2 = std::identity>
	raze_nodiscard constexpr raze_always_inline bool
	operator()(It1 first1, Sent1 last1, It2 first2, Sent2 last2,
		Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {}) const
			requires(std::indirect_strict_weak_order<Comp,
				std::projected<It1, Proj1>, std::projected<It2, Proj2>>)
	{
		return this->dispatch(get_source(std::move(first1), std::move(last1)),
			get_source(std::move(first2), std::move(last2)),
			traits::fwd_fn(comp), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}

	template <std::ranges::input_range R1, std::ranges::input_range R2,
		class Comp = std::less<>, class Proj1 = std::identity, class Proj2 = std::identity>
	raze_nodiscard constexpr raze_always_inline bool
	operator()(R1&& r1, R2&& r2, Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {}) const
		requires(std::indirect_strict_weak_order<Comp,
			std::projected<std::ranges::iterator_t<R1>, Proj1>,
			std::projected<std::ranges::iterator_t<R2>, Proj2>>)
	{
		return this->dispatch(get_source(std::forward<R1>(r1)), get_source(std::forward<R2>(r2)),
			traits::fwd_fn(comp), traits::fwd_fn(proj1), traits::fwd_fn(proj2));
	}
};

/**
 * @ingroup raze_algo_set
 * @razeheader{raze/algorithm/set/Includes.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks whether one sorted range is a subsequence (multiset subset) of another sorted range.
 *
 * 1) Returns `true` if every element of the sorted range `[first2, last2)` is found in the sorted
 *    range `[first1, last1)` with at least the same multiplicity, under `comp`, `proj1`, and `proj2`.
 *
 * 2) Same as (1), but uses `r1` and `r2` as the input ranges.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It1, std::sentinel_for<It1> Sent1,
 *           std::input_iterator It2, std::sentinel_for<It2> Sent2,
 *           class Comp = std::less<>,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp, std::projected<It1, Proj1>, std::projected<It2, Proj2>>)
 * constexpr bool
 * includes( It1 first1, Sent1 last1, It2 first2, Sent2 last2,
 *           Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R1, std::ranges::input_range R2,
 *           class Comp = std::less<>,
 *           class Proj1 = std::identity, class Proj2 = std::identity >
 *   requires(std::indirect_strict_weak_order<Comp,
 *                std::projected<std::ranges::iterator_t<R1>, Proj1>,
 *                std::projected<std::ranges::iterator_t<R2>, Proj2>>)
 * constexpr bool
 * includes( R1&& r1, R2&& r2,
 *           Comp comp = {}, Proj1 proj1 = {}, Proj2 proj2 = {} );
 * ```
 *
 * ### Parameters
 * - `first1`, `last1` - sorted superset candidate range
 * - `first2`, `last2` - sorted subset candidate range
 * - `r1`, `r2`        - sorted input ranges
 * - `comp`            - strict weak ordering comparator (defaults to `std::less<>`)
 * - `proj1`, `proj2`  - projections applied to each range (default to `std::identity`)
 *
 * ### Return value
 * `true` if the second range is included in the first (always `true` when the second range is empty), `false` otherwise.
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
 * #include <vector>
 * #include <raze/algorithm/set/Includes.h>
 *
 * int main() {
 *     const std::vector<int> a{1, 2, 3, 4, 5}, b{2, 4};
 *     std::cout << std::boolalpha << raze::algorithm::includes(a, b) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * true
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::set_intersection`
 * - `raze::algorithm::set_difference`
 */
constexpr inline auto includes = options::function_with_traits<includes_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_INCLUDES_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/set/Includes.h>
#  define RAZE_ALGO_TPL    includes_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_INCLUDES_H_ 1
#endif
