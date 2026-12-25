#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_BOYERMOORESEARCH_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FIND_BOYERMOORESEARCH_H_
#include <raze/options/Options.h>
#include <array>
#include <functional>
#include <iterator>
#include <ranges>
#include <unordered_map>
#include <utility>
#include <vector>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <std::random_access_iterator PatIt, class Pred = std::equal_to<>>
class boyer_moore_searcher {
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

	constexpr boyer_moore_searcher(PatIt pat_first, PatIt pat_last, Pred pred = {})
		: _pat_first(pat_first), _pat_last(pat_last),
		  _pat_len(static_cast<difference_type>(pat_last - pat_first)),
		  _pred(std::move(pred))
	{
		if (_pat_len <= 0) return;
		if constexpr (use_byte_table) {
			_bad_byte.fill(_pat_len);
			for (difference_type i = 0; i < _pat_len - 1; ++i)
				_bad_byte[static_cast<u8>(_pat_first[i])] = _pat_len - 1 - i;
		}
		else if constexpr (use_hash_table) {
			if (!std::is_constant_evaluated()) {
				for (difference_type i = 0; i < _pat_len - 1; ++i)
					_bad_map[_pat_first[i]] = _pat_len - 1 - i;
			}
		}
		if constexpr (use_byte_table || use_hash_table) {
			if (!std::is_constant_evaluated() || use_byte_table)
				build_good_suffix();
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
			difference_type shift = 0;
			while (shift <= hay_len - _pat_len) {
				difference_type j = _pat_len - 1;
				while (j >= 0 && algorithm::invoke(_pred, first[shift + j], _pat_first[j])) --j;
				if (j < 0) return { first + shift, first + shift + _pat_len };
				const auto bc = bad_char_skip(first[shift + j]) - (_pat_len - 1 - j);
				const auto gs = _good_suffix[static_cast<sizetype>(j)];
				shift += (bc > gs ? bc : gs) > 1 ? (bc > gs ? bc : gs) : 1;
			}
		}
		else if constexpr (use_hash_table) {
			if (!std::is_constant_evaluated()) {
				difference_type shift = 0;
				while (shift <= hay_len - _pat_len) {
					difference_type j = _pat_len - 1;
					while (j >= 0 && algorithm::invoke(_pred, first[shift + j], _pat_first[j])) --j;
					if (j < 0) return { first + shift, first + shift + _pat_len };
					const auto bc = bad_char_skip(first[shift + j]) - (_pat_len - 1 - j);
					const auto gs = _good_suffix[static_cast<sizetype>(j)];
					shift += (bc > gs ? bc : gs) > 1 ? (bc > gs ? bc : gs) : 1;
				}
			}
			else {
				for (difference_type shift = 0; shift <= hay_len - _pat_len; ++shift) {
					difference_type j = 0;
					while (j < _pat_len && algorithm::invoke(_pred, first[shift + j], _pat_first[j])) ++j;
					if (j == _pat_len) return { first + shift, first + shift + _pat_len };
				}
			}
		}
		else {
			for (difference_type shift = 0; shift <= hay_len - _pat_len; ++shift) {
				difference_type j = 0;
				while (j < _pat_len && algorithm::invoke(_pred, first[shift + j], _pat_first[j])) ++j;
				if (j == _pat_len) return { first + shift, first + shift + _pat_len };
			}
		}
		auto end_it = first + hay_len;
		return { end_it, end_it };
	}

private:
	struct empty_map_t {};

	raze_nodiscard constexpr difference_type bad_char_skip(const auto& ch) const noexcept(!use_hash_table) {
		if constexpr (use_byte_table) return _bad_byte[static_cast<u8>(ch)];
		else if constexpr (use_hash_table) {
			if (auto it = _bad_map.find(static_cast<value_type>(ch)); it != _bad_map.end()) return it->second;
			return _pat_len;
		}
		else return 1;
	}

	constexpr void build_good_suffix() {
		const auto m = static_cast<sizetype>(_pat_len);
		std::vector<difference_type> suffix(m, 0);
		suffix[m - 1] = _pat_len;
		difference_type g = _pat_len - 1;
		difference_type f = 0;
		for (difference_type i = _pat_len - 2; i >= 0; --i) {
			if (i > g && suffix[static_cast<sizetype>(i + _pat_len - 1 - f)] < i - g)
				suffix[static_cast<sizetype>(i)] = suffix[static_cast<sizetype>(i + _pat_len - 1 - f)];
			else {
				if (i < g) g = i;
				f = i;
				while (g >= 0 && algorithm::invoke(_pred, _pat_first[g], _pat_first[g + _pat_len - 1 - f])) --g;
				suffix[static_cast<sizetype>(i)] = f - g;
			}
		}
		_good_suffix.assign(m, _pat_len);
		sizetype j = 0;
		for (difference_type i = _pat_len - 1; i >= 0; --i) {
			if (suffix[static_cast<sizetype>(i)] == i + 1) {
				for (; j < static_cast<sizetype>(_pat_len - 1 - i); ++j)
					if (_good_suffix[j] == _pat_len) _good_suffix[j] = _pat_len - 1 - i;
			}
		}
		for (difference_type i = 0; i <= _pat_len - 2; ++i)
			_good_suffix[static_cast<sizetype>(_pat_len - 1 - suffix[static_cast<sizetype>(i)])] = _pat_len - 1 - i;
	}

	PatIt _pat_first;
	PatIt _pat_last;
	difference_type _pat_len;
	raze_no_unique_address Pred _pred;
	std::array<difference_type, 256> _bad_byte{};
	raze_no_unique_address std::conditional_t<use_hash_table, std::unordered_map<value_type, difference_type>, empty_map_t> _bad_map{};
	std::vector<difference_type> _good_suffix{};
};

template <class Traits>
struct boyer_moore_search_t : Traits {
	template <std::random_access_iterator HayIt, std::sentinel_for<HayIt> HaySent,
		std::random_access_iterator PatIt, std::sentinel_for<PatIt> PatSent,
		class Pred = std::equal_to<>>
	raze_nodiscard constexpr std::ranges::subrange<HayIt>
	operator()(HayIt first, HaySent last, PatIt pat_first, PatSent pat_last, Pred pred = {}) const {
		auto pat_end = std::ranges::next(pat_first, pat_last);
		boyer_moore_searcher<PatIt, Pred> searcher(pat_first, pat_end, std::move(pred));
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
 * @razeheader{raze/algorithm/find/BoyerMooreSearch.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Subsequence search using the Boyer-Moore algorithm (bad-character + good-suffix rules).
 */
constexpr inline auto boyer_moore_search = options::function_with_traits<boyer_moore_search_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
