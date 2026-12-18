#ifndef RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_
#define RAZE_GUARD_INCLUDE_RAZE_ALGORITHM_UNINITIALIZED_CONSTRUCTAT_H_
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
 * @razeheader{raze/algorithm/uninitialized/ConstructAt.h}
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
 * ### Example
 * ```cpp
 * #include <iostream>
 * #include <memory>
 * #include <string>
 * #include <raze/algorithm/uninitialized/ConstructAt.h>
 *
 * int main() {
 *     std::allocator<std::string> alloc;
 *     auto* p = alloc.allocate(1);
 *
 *     raze::algorithm::construct_at(p, 4, '*');
 *     std::cout << *p << '\n';
 *
 *     std::destroy_at(p);
 *     alloc.deallocate(p, 1);
 * }
 * ```
 *
 * Possible output:
 * ```text
 * ****
 * ```
 *
 * ### See also
 * - `raze::algorithm::destroy_at`
 * - `raze::algorithm::uninitialized_value_construct`
 */
constexpr inline auto construct_at = options::function_with_traits<construct_at_t>;

__RAZE_ALGORITHM_NAMESPACE_END
#endif
