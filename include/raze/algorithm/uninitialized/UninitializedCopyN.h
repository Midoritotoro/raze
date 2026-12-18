#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDCOPYN_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDCOPYN_H_
#include <raze/algorithm/uninitialized/UninitializedCopy.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct uninitialized_copy_n_t : Traits {
	template <std::input_iterator InIt, detail::nothrow_forward_iterator OutIt,
		detail::nothrow_sentinel_for<OutIt> Sent>
	constexpr raze_always_inline std::ranges::uninitialized_copy_n_result<InIt, OutIt>
	operator()(InIt ifirst, std::iter_difference_t<InIt> n, OutIt ofirst, Sent olast) const
		requires(std::constructible_from<std::iter_value_t<OutIt>, std::iter_reference_t<InIt>>)
	{
		if (n <= 0) return { std::move(ifirst), std::move(ofirst) };
		auto r = uninitialized_copy[Traits::traits()](
			std::counted_iterator<InIt>(std::move(ifirst), n), std::default_sentinel,
			std::move(ofirst), std::move(olast));
		return { std::move(r.in).base(), std::move(r.out) };
	}
};

/**
 * @ingroup raze_algo_uninitialized
 * @razeheader{raze/algorithm/uninitialized/UninitializedCopyN.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Copy-constructs up to `n` objects into an uninitialized destination range.
 *
 * 1) Copies at most `n` elements starting at `ifirst` into uninitialized storage `[ofirst, olast)`
 *    with strong exception safety.
 *
 * ### Declarations
 * ```cpp
 * template< std::input_iterator InIt, nothrow_forward_iterator OutIt, nothrow_sentinel_for<OutIt> Sent >
 *   requires(std::constructible_from<std::iter_value_t<OutIt>, std::iter_reference_t<InIt>>)
 * constexpr std::ranges::uninitialized_copy_n_result<InIt, OutIt>
 * uninitialized_copy_n( InIt ifirst, std::iter_difference_t<InIt> n, OutIt ofirst, Sent olast );
 * ```
 *
 * ### Parameters
 * - `ifirst`          - beginning of source sequence
 * - `n`               - maximum number of elements to copy
 * - `ofirst`, `olast` - uninitialized destination range
 *
 * ### Return value
 * A `std::ranges::uninitialized_copy_n_result` `{in, out}`.
 *
 * ### Complexity
 * Linear: `min(max(n, 0), distance(ofirst, olast))` constructions.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <memory>
 * #include <vector>
 * #include <raze/algorithm/uninitialized/UninitializedCopyN.h>
 *
 * int main() {
 *     const std::vector<int> src{10, 20, 30, 40};
 *     std::allocator<int> alloc;
 *     auto* dst = alloc.allocate(3);
 *
 *     raze::algorithm::uninitialized_copy_n(src.begin(), 3, dst, dst + 3);
 *     for (int i = 0; i < 3; ++i) std::cout << dst[i] << ' ';
 *     std::cout << '\n';
 *
 *     std::destroy_n(dst, 3);
 *     alloc.deallocate(dst, 3);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 10 20 30
 * ```
 *
 * ### See also
 * - `raze::algorithm::uninitialized_copy`
 * - `raze::algorithm::uninitialized_move_n`
 */
constexpr inline auto uninitialized_copy_n = options::function_with_traits<uninitialized_copy_n_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
