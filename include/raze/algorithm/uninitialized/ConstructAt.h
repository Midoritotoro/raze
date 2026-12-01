#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#    define RAZE_P10_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#    define RAZE_P20_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#    define RAZE_P30_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#    define RAZE_P40_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#    define RAZE_P50_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/options/Options.h>
#include <memory>
#include <utility>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits>
struct construct_at_t : Traits {
	template <class T, class... Args>
	constexpr raze_always_inline T* operator()(T* location, Args&&... args) const
		requires(requires { std::construct_at(location, std::forward<Args>(args)...); })
	{
		return std::construct_at(location, std::forward<Args>(args)...);
	}
};

/**
 * @ingroup raze_algo_uninitialized
 * @memberof raze::algorithm
 * @hideinitializer
 * @brief Constructs an object of type `T` in-place at the storage pointed to by `location`.
 *
 * 1) Creates a `T` object at `location` initialized with `std::forward<Args>(args)...` via `std::construct_at`.
 *
 * ### Declarations
 * ```cpp
 * template< class T, class... Args >
 * constexpr T* construct_at( T* location, Args&&... args );
 * ```
 *
 * ### Parameters
 * - `location` - pointer to properly aligned uninitialized storage
 * - `args...`  - constructor arguments forwarded to `T`
 *
 * ### Return value
 * Pointer to the newly constructed object (`location`).
 *
 * ### Complexity
 * Constant (cost of constructing `T`).
 *
 * ### Options
 * Accepts standard modifiers from @ref raze_options.
 *
 * ### See also
 * - `raze::algorithm::destroy_at`
 * - `raze::algorithm::uninitialized_value_construct`
 */
constexpr inline auto construct_at = options::function_with_traits<construct_at_t>;

__RAZE_ALGORITHM_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
