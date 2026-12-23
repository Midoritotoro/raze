#if (!defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_REDUCE_H_)) || \
    ( defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REDUCE_H_))
#if !defined(__RAZE_IN_FOREACH_PASS)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_NUMERIC_REDUCE_H_ 1
#endif
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceHelpers.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <raze/options/Options.h>
#include <functional>
#include <iterator>
#include <src/raze/algorithm/numeric/ReduceParallel.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct reduce_t : Traits, dispatchable<reduce_t<Traits>> {
	template <source Source, class T, class BinaryOp>
	struct kernel : reduce_kernel<false, Traits, Source, T, BinaryOp> {
		using base_type = reduce_kernel<false, Traits, Source, T, BinaryOp>;
		using base_type::operator();
		using typename base_type::unchecked_iterator_type;
		using typename base_type::unchecked_sentinel_type;

		constexpr explicit kernel(Source&& src, T init, BinaryOp op)
			: base_type(std::forward<Source>(src), std::move(init), std::move(op)) {}

		template <class ParTraits>
		raze_always_inline void operator()(parallel_tag, const ParTraits& tr, sizetype count)
			requires(par::can_read_iter<unchecked_iterator_type, unchecked_sentinel_type> &&
				std::is_constructible_v<T, std::iter_reference_t<unchecked_iterator_type>> &&
				std::is_copy_constructible_v<BinaryOp> &&
				std::invocable<BinaryOp&, T, T> &&
				std::is_move_assignable_v<T>)
		{
			par::numeric_reduce<reduce_t, base_type::vectorizable(), base_type::kind>(
				tr, this->_it, count, this->_init, this->_op);
		}
	};

	template <std::input_iterator It, std::sentinel_for<It> Sent>
	raze_nodiscard constexpr raze_always_inline std::iter_value_t<It>
	operator()(It first, Sent last) const
		requires(std::default_initializable<std::iter_value_t<It>>)
	{
		return (*this)(std::move(first), std::move(last), std::iter_value_t<It>{}, std::plus<>{});
	}

	template <std::ranges::input_range R>
	raze_nodiscard constexpr raze_always_inline std::ranges::range_value_t<R>
	operator()(R&& r) const
		requires(std::default_initializable<std::ranges::range_value_t<R>>)
	{
		return (*this)(std::forward<R>(r), std::ranges::range_value_t<R>{}, std::plus<>{});
	}

	template <std::input_iterator It, std::sentinel_for<It> Sent,
		class T = std::iter_value_t<It>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(It first, Sent last, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::iter_reference_t<It>>)
	{
		return this->dispatch(get_source(std::move(first), std::move(last)),
			std::move(init), traits::fwd_fn(op));
	}

	template <std::ranges::input_range R,
		class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<>>
	raze_nodiscard constexpr raze_always_inline T
	operator()(R&& r, T init, BinaryOp op = {}) const
		requires(std::invocable<BinaryOp&, T, std::ranges::range_reference_t<R>>)
	{
		return this->dispatch(get_source(std::forward<R>(r)),
			std::move(init), traits::fwd_fn(op));
	}
};

/**
 * @ingroup raze_algo_numeric
 * @razeheader{raze/algorithm/numeric/Reduce.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Reduces a range of elements using a binary associative/commutative operation.
 *
 * 1) Reduces `[first, last)` starting from `std::iter_value_t<It>{}` using `std::plus<>`.
 *
 * 2) Same as (1), using range `r`.
 *
 * 3) Reduces `[first, last)` starting from `init` using `op`.
 *
 * 4) Same as (3), using range `r`.
 *
 * ### Declarations
 * ```cpp
 * // (1) Iterator-sentinel default sum overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent >
 * constexpr std::iter_value_t<It> reduce( It first, Sent last );
 *
 * // (2) Range default sum overload
 * template< std::ranges::input_range R >
 * constexpr std::ranges::range_value_t<R> reduce( R&& r );
 *
 * // (3) Iterator-sentinel custom init/op overload
 * template< std::input_iterator It, std::sentinel_for<It> Sent,
 *           class T = std::iter_value_t<It>, class BinaryOp = std::plus<> >
 * constexpr T reduce( It first, Sent last, T init, BinaryOp op = {} );
 *
 * // (4) Range custom init/op overload
 * template< std::ranges::input_range R,
 *           class T = std::ranges::range_value_t<R>, class BinaryOp = std::plus<> >
 * constexpr T reduce( R&& r, T init, BinaryOp op = {} );
 * ```
 *
 * ### Parameters
 * - `first`, `last` - input range of elements
 * - `r`             - input range of elements
 * - `init`          - initial value
 * - `op`            - associative and commutative binary reduction operation (defaults to `std::plus<>`)
 *
 * ### Return value
 * The reduced value.
 *
 * ### Complexity
 * Linear: `O(N)` applications of `op`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options (see @ref dynamic_dispatch and @ref vectorization_semantics).
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <vector>
 * #include <raze/algorithm/numeric/Reduce.h>
 *
 * int main() {
 *     const std::vector<int> v{1, 2, 3, 4, 5};
 *     std::cout << raze::algorithm::reduce(v) << '\n';
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 15
 * ```
 *
 * ### See also
 * - @ref raze_options
 * - @ref dynamic_dispatch
 * - @ref vectorization_semantics
 * - `raze::algorithm::accumulate`
 * - `raze::algorithm::transform_reduce`
 */
constexpr inline auto reduce = options::function_with_traits<reduce_t>[options::unroll<4>];

__RAZE_ALGORITHM_NAMESPACE_END
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_MT_REDUCE_H_)
#  define RAZE_ALGO_HEADER <raze/algorithm/numeric/Reduce.h>
#  define RAZE_ALGO_TPL    reduce_t
#  include <src/raze/arch/AutoMultiTarget.h>
#  define RAZE_MT_REDUCE_H_ 1
#endif
