#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_APPLYREVERSEPERMUTATION_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_ORDER_APPLYREVERSEPERMUTATION_H_
#include <raze/options/Options.h>
#include <src/raze/utility/Assert.h>
#include <iterator>
#include <utility>
#include <vector>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct apply_reverse_permutation_t : Traits {
	template <std::random_access_iterator RaIt, std::sentinel_for<RaIt> RaSent,
		std::random_access_iterator IdxIt, std::sentinel_for<IdxIt> IdxSent>
	constexpr void operator()(RaIt item_first, RaSent item_last, IdxIt ind_first, IdxSent ind_last) const
		requires(std::movable<std::iter_value_t<RaIt>> && std::integral<std::iter_value_t<IdxIt>>)
	{
		const auto n = static_cast<sizetype>(std::ranges::distance(item_first, item_last));
		raze_assert(static_cast<sizetype>(std::ranges::distance(ind_first, ind_last)) == n);
		if (n <= 1) return;

		constexpr sizetype stack_words = 16;
		u64 stack_bits[stack_words]{};
		std::vector<u64> heap_bits;
		u64* visited = stack_bits;
		if (n > stack_words * 64) {
			heap_bits.assign((n + 63) / 64, 0u);
			visited = heap_bits.data();
		}

		auto is_done = [visited](sizetype i) noexcept { return (visited[i >> 6] & (u64(1) << (i & 63))) != 0; };
		auto mark_done = [visited](sizetype i) noexcept { visited[i >> 6] |= (u64(1) << (i & 63)); };

		for (sizetype i = 0; i < n; ++i) {
			if (is_done(i)) continue;
			auto next = static_cast<sizetype>(ind_first[static_cast<std::iter_difference_t<IdxIt>>(i)]);
			if (next == i) {
				mark_done(i);
				continue;
			}
			auto carry = std::move(item_first[static_cast<std::iter_difference_t<RaIt>>(i)]);
			mark_done(i);
			while (next != i) {
				auto& slot = item_first[static_cast<std::iter_difference_t<RaIt>>(next)];
				auto tmp = std::move(slot);
				slot = std::move(carry);
				carry = std::move(tmp);
				mark_done(next);
				next = static_cast<sizetype>(ind_first[static_cast<std::iter_difference_t<IdxIt>>(next)]);
			}
			item_first[static_cast<std::iter_difference_t<RaIt>>(i)] = std::move(carry);
		}
	}

	template <std::ranges::random_access_range R1, std::ranges::random_access_range R2>
	constexpr void operator()(R1&& items, R2&& indices) const
		requires(std::movable<std::ranges::range_value_t<R1>> && std::integral<std::ranges::range_value_t<R2>>)
	{
		(*this)(std::ranges::begin(items), std::ranges::end(items),
			std::ranges::begin(indices), std::ranges::end(indices));
	}
};

/**
 * @ingroup raze_algo_order
 * @razeheader{raze/algorithm/order/ApplyReversePermutation.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Reorders `items` in-place so `result[indices[i]] = old_items[i]` without modifying `indices`.
 */
constexpr inline auto apply_reverse_permutation = options::function_with_traits<apply_reverse_permutation_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
