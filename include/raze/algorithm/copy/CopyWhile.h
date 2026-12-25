#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPYWHILE_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_COPY_COPYWHILE_H_
#include <raze/algorithm/copy/Copy.h>
#include <raze/algorithm/find/FindIfNot.h>
#include <functional>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct copy_while_t : Traits {
	template <std::input_iterator It, std::sentinel_for<It> Sent, std::weakly_incrementable Out,
		class Predicate, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::in_out_result<It, Out>
	operator()(It first, Sent last, Out out, Predicate pred, Proj proj = {}) const
		requires(std::indirect_unary_predicate<Predicate, std::projected<It, Proj>> &&
			std::indirectly_copyable<It, Out>)
	{
		if constexpr (std::forward_iterator<It> && !options::is_fscalar<Traits>()) {
			if (!std::is_constant_evaluated()) {
				auto stop = find_if_not[Traits::traits()](first, std::move(last), traits::fwd_fn(pred), traits::fwd_fn(proj));
				return copy[Traits::traits()](std::move(first), std::move(stop), std::move(out));
			}
		}
		for (; first != last; ++first, ++out) {
			if (!algorithm::invoke(pred, algorithm::invoke(proj, *first))) break;
			*out = *first;
		}
		return { std::move(first), std::move(out) };
	}

	template <std::ranges::input_range R, std::weakly_incrementable Out,
		class Predicate, class Proj = std::identity>
	constexpr raze_always_inline std::ranges::in_out_result<std::ranges::borrowed_iterator_t<R>, Out>
	operator()(R&& r, Out out, Predicate pred, Proj proj = {}) const
		requires(std::indirect_unary_predicate<Predicate, std::projected<std::ranges::iterator_t<R>, Proj>> &&
			std::indirectly_copyable<std::ranges::iterator_t<R>, Out>)
	{
		return (*this)(std::ranges::begin(r), std::ranges::end(r), std::move(out),
			traits::fwd_fn(pred), traits::fwd_fn(proj));
	}
};

/**
 * @ingroup raze_algo_copy
 * @razeheader{raze/algorithm/copy/CopyWhile.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Copies elements from the prefix of a range while `pred` holds.
 *
 * Uses SIMD-accelerated `find_if_not` + `copy` on forward iterators and a single-pass loop otherwise.
 */
constexpr inline auto copy_while = options::function_with_traits<copy_while_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
