#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISDECREASING_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISDECREASING_H_
#include <raze/algorithm/order/IsSorted.h>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct is_decreasing_t : Traits {
	template <std::forward_iterator It, std::sentinel_for<It> Sent, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(It first, Sent last, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<std::greater<>, std::projected<It, Proj>>)
	{
		return is_sorted[Traits::traits()](std::move(first), std::move(last), std::greater<>{}, traits::fwd_fn(proj));
	}

	template <std::ranges::forward_range R, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(R&& r, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<std::greater<>, std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return is_sorted[Traits::traits()](std::forward<R>(r), std::greater<>{}, traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_order
 * @razeheader{raze/algorithm/order/IsDecreasing.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks whether a range is non-increasing (`a[i] >= a[i + 1]`).
 *
 * Delegates to SIMD-accelerated `raze::algorithm::is_sorted` with `std::greater<>`.
 */
constexpr inline auto is_decreasing = options::function_with_traits<is_decreasing_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
