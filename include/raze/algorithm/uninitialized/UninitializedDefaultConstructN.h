#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_
#include <raze/algorithm/uninitialized/UninitializedDefaultConstruct.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct uninitialized_default_construct_n_t : Traits {
	template <detail::nothrow_forward_iterator It>
	constexpr raze_always_inline It operator()(It first, std::iter_difference_t<It> n) const
		requires(std::default_initializable<std::iter_value_t<It>>)
	{
		if (n <= 0) return first;
		return uninitialized_default_construct[Traits::traits()](
			std::counted_iterator<It>(std::move(first), n), std::default_sentinel).base();
	}
};

/**
 * @ingroup raze_algo_uninitialized
 * @razeheader{raze/algorithm/uninitialized/UninitializedDefaultConstructN.h}
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Default-constructs `n` objects in uninitialized storage with strong exception safety.
 *
 * 1) Default-initializes `n` elements starting at `first`. If an exception is thrown, all previously
 *    constructed objects are destroyed. If `n <= 0`, does nothing.
 *
 * ### Declarations
 * ```cpp
 * template< nothrow_forward_iterator It >
 *   requires(std::default_initializable<std::iter_value_t<It>>)
 * constexpr It uninitialized_default_construct_n( It first, std::iter_difference_t<It> n );
 * ```
 *
 * ### Parameters
 * - `first` - beginning of uninitialized storage
 * - `n`     - number of objects to default-construct
 *
 * ### Return value
 * Iterator past the last constructed object (`first + max(n, 0)`).
 *
 * ### Complexity
 * Linear in `n`.
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options.
 *
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <memory>
 * #include <raze/algorithm/uninitialized/UninitializedDefaultConstructN.h>
 *
 * struct S {
 *     int value = 7;
 * };
 *
 * int main() {
 *     std::allocator<S> alloc;
 *     auto* p = alloc.allocate(4);
 *
 *     raze::algorithm::uninitialized_default_construct_n(p, 4);
 *     for (int i = 0; i < 4; ++i) std::cout << p[i].value << ' ';
 *     std::cout << '\n';
 *
 *     std::destroy_n(p, 4);
 *     alloc.deallocate(p, 4);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * 7 7 7 7
 * ```
 *
 * ### See also
 * - `raze::algorithm::uninitialized_default_construct`
 * - `raze::algorithm::uninitialized_value_construct_n`
 */
constexpr inline auto uninitialized_default_construct_n =
	options::function_with_traits<uninitialized_default_construct_n_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
