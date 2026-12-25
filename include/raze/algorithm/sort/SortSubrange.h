#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SORT_SORTSUBRANGE_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_SORT_SORTSUBRANGE_H_
#include <raze/algorithm/sort/NthElement.h>
#include <raze/algorithm/sort/PartialSort.h>
#include <functional>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct sort_subrange_t : Traits {
	template <std::random_access_iterator RaIt, std::sentinel_for<RaIt> Sent, class Comp = std::less<>, class Proj = std::identity>
	constexpr raze_always_inline void
	operator()(RaIt first, Sent last, RaIt sub_first, RaIt sub_last, Comp comp = {}, Proj proj = {}) const
		requires(std::sortable<RaIt, Comp, Proj>)
	{
		if (sub_first == sub_last) return;
		auto last_it = std::ranges::next(sub_last, last);
		if (sub_first != first)
			nth_element[Traits::traits()](first, sub_first, last_it, comp, proj);
		partial_sort[Traits::traits()](sub_first, sub_last, last_it, comp, proj);
	}

	template <std::ranges::random_access_range R, class Comp = std::less<>, class Proj = std::identity>
	constexpr raze_always_inline void
	operator()(R&& r, std::ranges::iterator_t<R> sub_first, std::ranges::iterator_t<R> sub_last,
		Comp comp = {}, Proj proj = {}) const
		requires(std::sortable<std::ranges::iterator_t<R>, Comp, Proj>)
	{
		(*this)(std::ranges::begin(r), std::ranges::end(r), std::move(sub_first), std::move(sub_last), comp, proj);
	}
};

/**
 * @ingroup raze_algo_sort
 * @razeheader{raze/algorithm/sort/SortSubrange.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Arranges `[sub_first, sub_last)` to hold the exact sorted elements from `[first, last)` for those positions.
 */
constexpr inline auto sort_subrange = options::function_with_traits<sort_subrange_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
