#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_ACCUMULATE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ACCUMULATE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_ACCUMULATE_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceHelpers.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <raze/options/Options.h>
#include <functional>
#include <iterator>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct accumulate_t : Traits, dispatchable<accumulate_t<Traits>> {
	template <source Source, class T, class BinaryOp>
	struct kernel : reduce_kernel<true, Traits, Source, T, BinaryOp> {
		using base_type = reduce_kernel<true, Traits, Source, T, BinaryOp>;
		constexpr explicit kernel(Source&& src, T init, BinaryOp op)
			: base_type(std::forward<Source>(src), std::move(init), std::move(op)) {}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class T = std::iter_value_t<It>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It first, Sent last, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::iter_reference_t<It>> &&
			std::assignable_from<T&, std::invoke_result_t<BinaryOp&, T, std::iter_reference_t<It>>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			std::move(init), traits::fwd_fn(op));
	}

	template <std::ranges::input_range R,
		class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(R&& r, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::ranges::range_reference_t<R>> &&
			std::assignable_from<T&, std::invoke_result_t<BinaryOp&, T, std::ranges::range_reference_t<R>>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			std::move(init), traits::fwd_fn(op));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/Accumulate.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Computes the left-to-right sum or generalized accumulation of elements in a range.
 *
 * 1) Sequentially updates `init = std::invoke(op, std::move(init), *i)` for each element in `[first, last)`.
 *
 * 2) Same as (1), but uses `r` as the source range.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class T = std::iter_value_t<It>, class BinaryOp = std::plus<> >
 * constexpr T
 * accumulate( It first, Sent last, T init, BinaryOp op = {} );
 *
 * // (2) Range overload
 * template< std::ranges::input_range R,
 *           class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<> >
 * constexpr T
 * accumulate( R&& r, T init, BinaryOp op = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - input range of elements
 * - `r`             - input range of elements
 * - `init`          - initial accumulator value
 * - `op`            - binary accumulation operation (defaults to `std::plus<>`)
 *
 * ### Return value
 * The accumulated value of type `T`.
 *
 * ### Complexity
 * Linear: exactly `N` applications of `op`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/Accumulate.h>
 *
 * int main() {
 *     const std::vector<int> v{1, 2, 3, 4};
 *     std::cout << raze::algorithm::accumulate(v, 0) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 10
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::reduce`
 * - `raze::algorithm::fold_left`
 */
constexpr inline auto accumulate = options::function_with_traits<accumulate_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_ACCUMULATE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/Accumulate.h>
#  define RAZE_ALGO_TPL    accumulate_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_ACCUMULATE_H_ 1
#endif
