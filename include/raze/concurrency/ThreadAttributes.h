#pragma once

#include <raze/Types.h>
#include <src/raze/RazeNamespace.h>

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/ThreadAttributes.h}
 * @brief Scheduling priority hint applied to newly launched `raze::concurrency::thread` instances.
 */
enum class thread_priority : u8 {
	normal = 0, ///< Default OS scheduling priority.
	high   = 1  ///< Elevated scheduling priority (best-effort; OS-dependent).
};

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/ThreadAttributes.h}
 * @brief OS-agnostic creation attributes for `raze::concurrency::thread::start`.
 */
struct thread_attributes {
	sizetype        stack_reserve = 0;                       ///< Stack reserve size in bytes (`0` uses OS default).
	thread_priority priority      = thread_priority::normal; ///< Scheduling priority hint.
	i32             core_affinity = -1;                      ///< Logical CPU core index to pin to (`-1` leaves unpinned).
};

__RAZE_CONCURRENCY_NAMESPACE_END

