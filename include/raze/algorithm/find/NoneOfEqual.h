#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_NONEOFEQUAL_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_NONEOFEQUAL_H_
#include <raze/algorithm/find/NoneOf.h>
#include <src/raze/algorithm/EqualTo.h>
#include <src/raze/algorithm/ProjectedValue.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct none_of_equal_t : Traits {
	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class Projection = std::identity, class T = projected_value_t<It, Projection>>
	raze_nodiscard constexpr raze_always_inline bool operator()(It first, Sent last, const T& value, Projection proj = {}) const
		requires(std::indirect_binary_predicate<std::ranges::equal_to, std::projected<It, Projection>, const T*>)
	{
		return algorithm::with_equal_to<std::iter_value_t<It>, Projection>(value,
			[&](auto&& eq) raze_always_inline_lambda {
				return none_of[Traits::traits()](std::move(first), std::move(last),
					std::forward<decltype(eq)>(eq), traits::fwd_fn(proj));
			});
	}

	template <std::ranges::input_range R,
		class Projection = std::identity, class T = projected_value_t<std::ranges::iterator_t<R>, Projection>>
	raze_nodiscard constexpr raze_always_inline bool operator()(R&& r, const T& value, Projection proj = {}) const
		requires(std::indirect_binary_predicate<std::ranges::equal_to,
			std::projected<std::ranges::iterator_t<R>, Projection>, const T*>)
	{
		return algorithm::with_equal_to<std::ranges::range_value_t<R>, Projection>(value,
			[&](auto&& eq) raze_always_inline_lambda {
				return none_of[Traits::traits()](std::forward<R>(r),
					std::forward<decltype(eq)>(eq), traits::fwd_fn(proj));
			});
	}
};

/**
 * @ingroup raze_algo_query
 * @razeheader{raze/algorithm/find/NoneOfEqual.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks if no element in a range compares equal to a given value.
 *
 * Delegates to `raze::algorithm::none_of` with a SIMD-vectorizable equality predicate.
 */
constexpr inline auto none_of_equal = options::function_with_traits<none_of_equal_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
