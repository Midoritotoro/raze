#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_ISPARTITIONEDUNTIL_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_ISPARTITIONEDUNTIL_H_
#include <raze/algorithm/find/FindIf.h>
#include <raze/algorithm/find/FindIfNot.h>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct is_partitioned_until_t : Traits {
	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class Predicate, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline It
	operator()(It first, Sent last, Predicate pred, Proj proj = {}) const
		requires(std::indirect_unary_predicate<Predicate, std::projected<It, Proj>>)
	{
		auto it = find_if_not[Traits::traits()](std::move(first), last, traits::fwd_fn(pred), traits::fwd_fn(proj));
		return find_if[Traits::traits()](std::move(it), std::move(last), traits::fwd_fn(pred), traits::fwd_fn(proj));
	}

	template <std::ranges::input_range R, class Predicate, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline std::ranges::borrowed_iterator_t<R>
	operator()(R&& r, Predicate pred, Proj proj = {}) const
		requires(std::indirect_unary_predicate<Predicate,
			std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r), traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_partition
 * @razeheader{raze/algorithm/partition/IsPartitionedUntil.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Returns the first iterator violating the partition property for `pred`, or `last`.
 *
 * Implemented via SIMD-accelerated `find_if_not` followed by `find_if`.
 */
constexpr inline auto is_partitioned_until = options::function_with_traits<is_partitioned_until_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
