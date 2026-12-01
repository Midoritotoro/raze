#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#    define RAZE_P10_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#    define RAZE_P20_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#    define RAZE_P30_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#    define RAZE_P40_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#    define RAZE_P50_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_UNINITIALIZEDDEFAULTCONSTRUCTN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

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
 * ### See also
 * - `raze::algorithm::uninitialized_default_construct`
 * - `raze::algorithm::uninitialized_value_construct_n`
 */
constexpr inline auto uninitialized_default_construct_n =
	options::function_with_traits<uninitialized_default_construct_n_t>;

__RAZE_ALGORITHM_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
