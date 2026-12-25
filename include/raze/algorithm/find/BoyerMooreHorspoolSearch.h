#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_BOYERMOOREHORSPOOLSEARCH_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_BOYERMOOREHORSPOOLSEARCH_H_
#include <raze/options/Options.h>
#include <array>
#include <functional>
#include <iterator>
#include <ranges>
#include <unordered_map>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <std::random_access_iterator PatIt, class Pred = std::equal_to<>>
class boyer_moore_horspool_searcher {
public:
	using value_type = std::iter_value_t<PatIt>;
	using difference_type = std::iter_difference_t<PatIt>;
	static constexpr bool use_byte_table =
		sizeof(value_type) == 1 && std::integral<value_type> &&
		(std::same_as<std::remove_cvref_t<Pred>, std::equal_to<>> ||
		 std::same_as<std::remove_cvref_t<Pred>, std::equal_to<value_type>> ||
		 std::same_as<std::remove_cvref_t<Pred>, std::ranges::equal_to>);
	static constexpr bool use_hash_table =
		!use_byte_table &&
		(std::same_as<std::remove_cvref_t<Pred>, std::equal_to<>> ||
		 std::same_as<std::remove_cvref_t<Pred>, std::equal_to<value_type>> ||
		 std::same_as<std::remove_cvref_t<Pred>, std::ranges::equal_to>) &&
		requires(const value_type& v) { std::hash<value_type>{}(v); };

	constexpr boyer_moore_horspool_searcher(PatIt pat_first, PatIt pat_last, Pred pred = {})
		: _pat_first(pat_first), _pat_last(pat_last),
		  _pat_len(static_cast<difference_type>(pat_last - pat_first)),
		  _pred(std::move(pred))
	{
		if (_pat_len <= 0) return;
		if constexpr (use_byte_table) {
			_skip_byte.fill(_pat_len);
			for (difference_type i = 0; i < _pat_len - 1; ++i)
				_skip_byte[static_cast<u8>(_pat_first[i])] = _pat_len - 1 - i;
		}
		else if constexpr (use_hash_table) {
			if (!std::is_constant_evaluated()) {
				for (difference_type i = 0; i < _pat_len - 1; ++i)
					_skip_map[_pat_first[i]] = _pat_len - 1 - i;
			}
		}
	}

	template <std::random_access_iterator HayIt, std::sentinel_for<HayIt> HaySent>
	raze_nodiscard constexpr std::ranges::subrange<HayIt> operator()(HayIt first, HaySent last) const {
		if (_pat_len <= 0) return { first, first };
		const auto hay_len = std::ranges::distance(first, last);
		if (hay_len < _pat_len) {
			auto end_it = first + hay_len;
			return { end_it, end_it };
		}

		if constexpr (use_byte_table) {
			const difference_type limit = hay_len - _pat_len;
			difference_type pos = 0;
			while (pos <= limit) {
				difference_type j = _pat_len - 1;
				while (j >= 0 && algorithm::invoke(_pred, first[pos + j], _pat_first[j])) --j;
				if (j < 0) return { first + pos, first + pos + _pat_len };
				pos += lookup_skip(first[pos + _pat_len - 1]);
			}
		}
		else if constexpr (use_hash_table) {
			if (!std::is_constant_evaluated()) {
				const difference_type limit = hay_len - _pat_len;
				difference_type pos = 0;
				while (pos <= limit) {
					difference_type j = _pat_len - 1;
					while (j >= 0 && algorithm::invoke(_pred, first[pos + j], _pat_first[j])) --j;
					if (j < 0) return { first + pos, first + pos + _pat_len };
					pos += lookup_skip(first[pos + _pat_len - 1]);
				}
			}
			else {
				for (difference_type pos = 0; pos <= hay_len - _pat_len; ++pos) {
					difference_type j = 0;
					while (j < _pat_len && algorithm::invoke(_pred, first[pos + j], _pat_first[j])) ++j;
					if (j == _pat_len) return { first + pos, first + pos + _pat_len };
				}
			}
		}
		else {
			for (difference_type pos = 0; pos <= hay_len - _pat_len; ++pos) {
				difference_type j = 0;
				while (j < _pat_len && algorithm::invoke(_pred, first[pos + j], _pat_first[j])) ++j;
				if (j == _pat_len) return { first + pos, first + pos + _pat_len };
			}
		}
		auto end_it = first + hay_len;
		return { end_it, end_it };
	}

private:
	struct empty_map_t {};

	raze_nodiscard constexpr difference_type lookup_skip(const auto& ch) const noexcept(!use_hash_table) {
		if constexpr (use_byte_table) return _skip_byte[static_cast<u8>(ch)];
		else if constexpr (use_hash_table) {
			if (auto it = _skip_map.find(static_cast<value_type>(ch)); it != _skip_map.end()) return it->second;
			return _pat_len;
		}
		else return 1;
	}

	PatIt _pat_first;
	PatIt _pat_last;
	difference_type _pat_len;
	raze_no_unique_address Pred _pred;
	std::array<difference_type, 256> _skip_byte{};
	raze_no_unique_address std::conditional_t<use_hash_table, std::unordered_map<value_type, difference_type>, empty_map_t> _skip_map{};
};

template <class Traits>
struct boyer_moore_horspool_search_t : Traits {
	template <std::random_access_iterator HayIt, std::sentinel_for<HayIt> HaySent,
		std::random_access_iterator PatIt, std::sentinel_for<PatIt> PatSent,
		class Pred = std::equal_to<>>
	raze_nodiscard constexpr std::ranges::subrange<HayIt>
	operator()(HayIt first, HaySent last, PatIt pat_first, PatSent pat_last, Pred pred = {}) const {
		auto pat_end = std::ranges::next(pat_first, pat_last);
		boyer_moore_horspool_searcher<PatIt, Pred> searcher(pat_first, pat_end, std::move(pred));
		return searcher(std::move(first), std::move(last));
	}

	template <std::ranges::random_access_range Hay, std::ranges::random_access_range Pat,
		class Pred = std::equal_to<>>
	raze_nodiscard constexpr std::ranges::borrowed_subrange_t<Hay>
	operator()(Hay&& hay, Pat&& pat, Pred pred = {}) const {
		return (*this)(std::ranges::begin(hay), std::ranges::end(hay),
			std::ranges::begin(pat), std::ranges::end(pat), std::move(pred));
	}
};

/**
 * @ingroup raze_algo_find
 * @razeheader{raze/algorithm/find/BoyerMooreHorspoolSearch.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Subsequence search using the Boyer-Moore-Horspool algorithm.
 */
constexpr inline auto boyer_moore_horspool_search = options::function_with_traits<boyer_moore_horspool_search_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
