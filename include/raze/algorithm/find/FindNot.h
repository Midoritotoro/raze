#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_FINDNOT_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_FINDNOT_H_
#include <raze/algorithm/find/FindIf.h>
#include <src/raze/algorithm/EqualTo.h>
#include <src/raze/algorithm/ProjectedValue.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct find_not_t : Traits {
	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class Projection = std::identity, class T = projected_value_t<It, Projection>>
	raze_nodiscard constexpr raze_always_inline It operator()(It first, Sent last, const T& value, Projection proj = {}) const
		requires(std::indirect_binary_predicate<std::ranges::not_equal_to, std::projected<It, Projection>, const T*>)
	{
		return algorithm::with_not_equal_to<std::iter_value_t<It>, Projection>(value,
			[&](auto&& ne) raze_always_inline_lambda {
				return find_if[Traits::traits()](std::move(first), std::move(last),
					std::forward<decltype(ne)>(ne), traits::fwd_fn(proj));
			});
	}

	template <std::ranges::input_range R,
		class Projection = std::identity, class T = projected_value_t<std::ranges::iterator_t<R>, Projection>>
	raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
	operator()(R&& r, const T& value, Projection proj = {}) const
		requires(std::indirect_binary_predicate<std::ranges::not_equal_to,
			std::projected<std::ranges::iterator_t<R>, Projection>, const T*>)
	{
		return algorithm::with_not_equal_to<std::ranges::range_value_t<R>, Projection>(value,
			[&](auto&& ne) raze_always_inline_lambda {
				return find_if[Traits::traits()](std::forward<R>(r),
					std::forward<decltype(ne)>(ne), traits::fwd_fn(proj));
			});
	}
};

/**
 * @ingroup raze_algo_find
 * @razeheader{raze/algorithm/find/FindNot.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Finds the first element in a range not equal to a given value.
 *
 * Delegates to `raze::algorithm::find_if` with a SIMD-vectorizable inequality predicate.
 */
constexpr inline auto find_not = options::function_with_traits<find_not_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
