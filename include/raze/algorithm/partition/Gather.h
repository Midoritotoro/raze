#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_GATHER_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_PARTITION_GATHER_H_
#include <raze/algorithm/partition/StablePartition.h>
#include <src/raze/algorithm/NotFn.h>
#include <functional>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct gather_t : Traits {
	template <std::bidirectional_iterator BiIt, std::sentinel_for<BiIt> Sent, class Predicate, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::subrange<BiIt>
	operator()(BiIt first, Sent last, BiIt pivot, Predicate pred, Proj proj = {}) const
		requires(std::permutable<BiIt> && std::indirect_unary_predicate<Predicate, std::projected<BiIt, Proj>>)
	{
		auto last_it = std::ranges::next(pivot, last);
		auto left = stable_partition[Traits::traits()](std::move(first), pivot,
			algorithm::make_not_fn(pred), proj).begin();
		auto right = stable_partition[Traits::traits()](std::move(pivot), std::move(last_it),
			pred, proj).begin();
		return { std::move(left), std::move(right) };
	}

	template <std::ranges::bidirectional_range R, class Predicate, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::borrowed_subrange_t<R>
	operator()(R&& r, std::ranges::iterator_t<R> pivot, Predicate pred, Proj proj = {}) const
		requires(std::permutable<std::ranges::iterator_t<R>> &&
			std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r), std::move(pivot), pred, proj);
	}
};

/**
 * @ingroup raze_algo_partition
 * @razeheader{raze/algorithm/partition/Gather.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Stably gathers all elements satisfying `pred` around `pivot`, returning the gathered subrange.
 */
constexpr inline auto gather = options::function_with_traits<gather_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
