#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISSTRICTLYINCREASING_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_ISSTRICTLYINCREASING_H_
#include <raze/algorithm/order/IsSorted.h>
#include <src/raze/vx/hw/configurable/bitwise/Not.h>
#include <functional>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

struct not_less_cmp {
	template <class A, class B>
	raze_always_inline constexpr auto operator()(const A& next, const B& curr) const noexcept {
		if constexpr (vx::simd_type<std::remove_cvref_t<A>> || vx::simd_type<std::remove_cvref_t<B>> ||
			vx::vla_simd_type<std::remove_cvref_t<A>> || vx::vla_simd_type<std::remove_cvref_t<B>>)
			return vx::bit_not(curr < next);
		else
			return !(curr < next);
	}
};

template <class Traits>
struct is_strictly_increasing_t : Traits {
	template <std::forward_iterator It, std::sentinel_for<It> Sent, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(It first, Sent last, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<not_less_cmp, std::projected<It, Proj>>)
	{
		return is_sorted[Traits::traits()](std::move(first), std::move(last), not_less_cmp{}, traits::fwd_fn(proj));
	}

	template <std::ranges::forward_range R, class Proj = std::identity>
	raze_nodiscard constexpr raze_always_inline bool operator()(R&& r, Proj proj = {}) const
		requires(std::indirect_strict_weak_order<not_less_cmp, std::projected<std::ranges::iterator_t<R>, Proj>>)
	{
		return is_sorted[Traits::traits()](std::forward<R>(r), not_less_cmp{}, traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_order
 * @razeheader{raze/algorithm/order/IsStrictlyIncreasing.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Checks whether a range is strictly increasing (`a[i] < a[i + 1]`).
 *
 * NaN-safe and SIMD-vectorizable via `raze::algorithm::is_sorted`.
 */
constexpr inline auto is_strictly_increasing = options::function_with_traits<is_strictly_increasing_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
