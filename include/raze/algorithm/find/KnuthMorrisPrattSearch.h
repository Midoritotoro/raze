#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_KNUTHMORRISPRATTSEARCH_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_KNUTHMORRISPRATTSEARCH_H_
#include <raze/options/Options.h>
#include <functional>
#include <iterator>
#include <ranges>
#include <utility>
#include <vector>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <std::forward_iterator PatIt, class Pred = std::equal_to<>>
class knuth_morris_pratt_searcher {
public:
	using value_type = std::iter_value_t<PatIt>;

	constexpr knuth_morris_pratt_searcher(PatIt pat_first, PatIt pat_last, Pred pred = {})
		: _pred(std::move(pred))
	{
		for (; pat_first != pat_last; ++pat_first)
			_pattern.push_back(*pat_first);

		const sizetype m = _pattern.size();
		if (m == 0) return;

		_lps.assign(m, 0);
		sizetype len = 0;
		for (sizetype i = 1; i < m;) {
			if (algorithm::invoke(_pred, _pattern[i], _pattern[len])) _lps[i++] = ++len;
			else if (len != 0) len = _lps[len - 1];
			else _lps[i++] = 0;
		}
	}

	template <std::forward_iterator HayIt, std::sentinel_for<HayIt> HaySent>
	raze_nodiscard constexpr std::ranges::subrange<HayIt> operator()(HayIt first, HaySent last) const {
		const sizetype m = _pattern.size();
		if (m == 0) return { first, first };

		HayIt cur = first;
		HayIt match_start = first;
		sizetype j = 0;
		while (cur != last) {
			if (algorithm::invoke(_pred, *cur, _pattern[j])) {
				if (j == 0) match_start = cur;
				++cur;
				++j;
				if (j == m) return { match_start, cur };
			}
			else if (j != 0) {
				const sizetype next_j = _lps[j - 1];
				std::ranges::advance(match_start, static_cast<std::iter_difference_t<HayIt>>(j - next_j));
				j = next_j;
			}
			else {
				++cur;
				match_start = cur;
			}
		}
		return { cur, cur };
	}

private:
	std::vector<value_type> _pattern{};
	std::vector<sizetype> _lps{};
	raze_no_unique_address Pred _pred;
};

template <class Traits>
struct knuth_morris_pratt_search_t : Traits {
	template <std::forward_iterator HayIt, std::sentinel_for<HayIt> HaySent,
		std::forward_iterator PatIt, std::sentinel_for<PatIt> PatSent,
		class Pred = std::equal_to<>>
	raze_nodiscard constexpr std::ranges::subrange<HayIt>
	operator()(HayIt first, HaySent last, PatIt pat_first, PatSent pat_last, Pred pred = {}) const {
		auto pat_end = pat_first;
		while (pat_end != pat_last) ++pat_end;
		knuth_morris_pratt_searcher<PatIt, Pred> searcher(pat_first, pat_end, std::move(pred));
		return searcher(std::move(first), std::move(last));
	}

	template <std::ranges::forward_range Hay, std::ranges::forward_range Pat,
		class Pred = std::equal_to<>>
	raze_nodiscard constexpr std::ranges::borrowed_subrange_t<Hay>
	operator()(Hay&& hay, Pat&& pat, Pred pred = {}) const {
		return (*this)(std::ranges::begin(hay), std::ranges::end(hay),
			std::ranges::begin(pat), std::ranges::end(pat), std::move(pred));
	}
};

/**
 * @ingroup raze_algo_find
 * @razeheader{raze/algorithm/find/KnuthMorrisPrattSearch.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Linear-time `O(N + M)` subsequence search using the Knuth-Morris-Pratt algorithm.
 */
constexpr inline auto knuth_morris_pratt_search = options::function_with_traits<knuth_morris_pratt_search_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
