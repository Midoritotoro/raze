#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_IOTAN_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_IOTAN_H_
#include <raze/algorithm/numeric/Iota.h>
#include <iterator>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct iota_n_t : Traits {
	template <std::input_or_output_iterator Out, class Size = std::iter_difference_t<Out>,
		class T = iter_value_or_void_t<Out>>
	constexpr raze_always_inline iota_result<Out, T>
	operator()(Out first, Size n, T value) const
		requires(std::weakly_incrementable<T> && std::indirectly_writable<Out, const T&>)
	{
		if (n <= 0) return { std::move(first), std::move(value) };
		if constexpr (std::random_access_iterator<Out>) {
			auto last = first + static_cast<std::iter_difference_t<Out>>(n);
			return iota[Traits::traits()](std::move(first), std::move(last), std::move(value));
		}
		else {
			auto res = iota[Traits::traits()](
				std::counted_iterator<Out>(std::move(first), static_cast<std::iter_difference_t<Out>>(n)),
				std::default_sentinel, std::move(value));
			return { std::move(res.out).base(), std::move(res.value) };
		}
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/IotaN.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Fills the first `n` elements starting at `first` with sequentially increasing values.
 *
 * Delegates to SIMD-accelerated `raze::algorithm::iota`.
 */
constexpr inline auto iota_n = options::function_with_traits<iota_n_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
