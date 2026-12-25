#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_ONEOF_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_ONEOF_H_
#include <raze/algorithm/find/FindIf.h>
#include <raze/algorithm/find/NoneOf.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct one_of_t : Traits {
	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class Predicate, class Projection = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(It first, Sent last, Predicate pred, Projection proj = {}) const
		requires(std::indirect_unary_predicate<Predicate, std::projected<It, Projection>>)
	{
		auto it = find_if[Traits::traits()](std::move(first), last, traits::fwd_fn(pred), traits::fwd_fn(proj));
		if (it == last) return false;
		return none_of[Traits::traits()](++it, std::move(last), traits::fwd_fn(pred), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R,
		class Predicate, class Projection = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(R&& r, Predicate pred, Projection proj = {}) const
		requires(std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<R>, Projection>>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r), traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_query
 * @razeheader{raze/algorithm/find/OneOf.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks if a unary predicate returns `true` for exactly one element in a range.
 *
 * Implemented via SIMD-accelerated `find_if` followed by `none_of` on the remainder.
 */
constexpr inline auto one_of = options::function_with_traits<one_of_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
