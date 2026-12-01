#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#    define RAZE_P10_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#    define RAZE_P20_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#    define RAZE_P30_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#    define RAZE_P40_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#    define RAZE_P50_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_FOLD_FOLDLEFTFIRSTWITHITER_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/algorithm/fold/FoldLeftWithIter.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct fold_left_first_with_iter_t : Traits, dispatchable<fold_left_first_with_iter_t<Traits>> {
	template <source Source, class F>
	struct kernel {
		using source_type = std::remove_cvref_t<Source>;
		using iterator_type = typename source_type::iterator_type;
		using unchecked_iterator_type = typename source_type::unchecked_iterator_type;
		using unchecked_sentinel_type = typename source_type::unchecked_sentinel_type;
		using result_value_type = std::decay_t<std::invoke_result_t<
			F&, std::iter_value_t<unchecked_iterator_type>, std::iter_reference_t<unchecked_iterator_type>>>;

		using vector_value_type = void;

		static consteval bool vectorizable() noexcept {
			return false;
		}

		raze_no_unique_address source_type _source;
		unchecked_iterator_type _it;
		raze_no_unique_address unchecked_sentinel_type _sent;
		raze_no_unique_address F _f;
		std::optional<result_value_type> _accum;

		constexpr explicit kernel(Source&& src, F f)
			: _source(std::forward<Source>(src)),
			  _it(_source.ubegin()),
			  _sent(_source.uend()),
			  _f(std::move(f))
		{}

		raze_always_inline constexpr void operator()() {
			if (_it == _sent) return;

			_accum.emplace(*_it);
			for (++_it; _it != _sent; ++_it)
				*_accum = std::invoke(_f, std::move(*_accum), *_it);
		}

		raze_nodiscard constexpr raze_always_inline
		std::ranges::fold_left_first_with_iter_result<iterator_type, std::optional<result_value_type>>
		result() {
			return { _source.wrap(std::move(_it)), std::move(_accum) };
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent, class F>
	raze_nodiscard constexpr raze_always_inline auto
	operator()(It first, Sent last, F f) const
		requires(std::constructible_from<std::iter_value_t<It>, std::iter_reference_t<It>> &&
			detail::indirectly_binary_left_foldable<F, std::iter_value_t<It>, It>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)), std::move(f));
	}

	template <std::ranges::input_range R, class F>
	raze_nodiscard constexpr raze_always_inline auto
	operator()(R&& r, F f) const
		requires(std::constructible_from<std::ranges::range_value_t<R>, std::ranges::range_reference_t<R>> &&
			detail::indirectly_binary_left_foldable<F, std::ranges::range_value_t<R>, std::ranges::iterator_t<R>>)
	{
		auto res = this->dispatch(get_source(std::forward<R>(r)), std::move(f));
		if constexpr (std::ranges::borrowed_range<R>)
			return res;
		else
			return std::ranges::fold_left_first_with_iter_result<std::ranges::dangling, decltype(res.value)>{
				std::ranges::dangling{}, std::move(res.value)
			};
	}
};

/**
 * @ingroup raze_algo_fold
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Left-folds a range using its first element as initial value, returning end iterator and optional result (C++23).
 *
 * 1) Left-folds `[first, last)` using `*first` as the initial accumulator and returns
 *    `{last, std::optional<U>}` (empty optional if `[first, last)` is empty).
 *
 * 2) Same as (1), but uses `r` as the source range.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent, class F >
 * constexpr std::ranges::fold_left_first_with_iter_result<It, std::optional<U>>
 * fold_left_first_with_iter( It first, Sent last, F f );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R, class F >
 * constexpr std::ranges::fold_left_first_with_iter_result<std::ranges::borrowed_iterator_t<R>, std::optional<U>>
 * fold_left_first_with_iter( R&& r, F f );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - input range to fold
 * - `r`             - input range to fold
 * - `f`             - binary fold callable `f(accum, elem)`
 *
 * ### Return value
 * A `std::ranges::fold_left_first_with_iter_result` `{in, value}`.
 *
 * ### Complexity
 * Linear: `max(N - 1, 0)` invocations of `f`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <functional>
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/fold/FoldLeftFirstWithIter.h>
 *
 * int main() {
 *     const std::vector<int> v{10, 2, 3};
 *     auto res = raze::algorithm::fold_left_first_with_iter(v, std::minus<>{});
 *     if (res.value) std::cout << *res.value << '\n';
 * }
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::fold_left_first`
 * - `raze::algorithm::fold_left_with_iter`
 */
constexpr inline auto fold_left_first_with_iter =
	options::function_with_traits<fold_left_first_with_iter_t>;

__RAZE_ALGORITHM_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
