#pragma once

#include <src/raze/concurrency/Config.h>
#include <src/raze/concurrency/platform/ThreadPlatform.h>
#include <raze/concurrency/ThreadAttributes.h>

#include <utility>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/Thread.h}
 * @brief Platform-independent CPU concurrency and affinity topology query helper.
 */
struct cpu_topology {
	/**
	 * @brief Returns the number of hardware threads available to the process (minimum `1`).
	 * @return Hardware concurrency count, or `1` when `RAZE_NO_THREADS` is defined.
	 */
	raze_nodiscard static u32 hardware_concurrency() noexcept {
#if RAZE_HAS_THREADS
		const unsigned int n = std::thread::hardware_concurrency();
		return n == 0 ? 1u : static_cast<u32>(n);
#else
		return 1u;
#endif
	}

	/**
	 * @brief Returns the list of logical CPU core indices permitted by the current affinity mask.
	 * @return Vector of core indices usable for `thread_attributes::core_affinity` (may be empty if unsupported).
	 */
	raze_nodiscard static std::vector<i32> available_cores() {
		return platform::os_cpu_topology::available_cores();
	}
};

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/Thread.h}
 * @brief Move-only cross-platform thread wrapper supporting stack size, priority, and core affinity.
 *
 * Uses native OS backends (Win32 `_beginthreadex`, POSIX `pthread`, or `std::thread` fallback).
 * Any uncaught exception escaping the user callable terminates via `fatal_error`.
 */
class thread final {
public:
	thread() noexcept = default;
	thread(thread&&) noexcept = default;
	thread& operator=(thread&&) noexcept = default;
	thread(const thread&) = delete;
	thread& operator=(const thread&) = delete;
	~thread() noexcept = default;

	/**
	 * @brief Launches a new OS thread with the given @p attr executing `task(args...)`.
	 *
	 * If this object already manages a joinable thread, it is joined before starting the new one.
	 *
	 * @tparam Task Invocable entry-point type.
	 * @tparam Args Argument types forwarded by value into the thread entry point.
	 * @param attr OS thread creation attributes (stack reserve, priority, core affinity).
	 * @param task Callable executed on the new thread.
	 * @param args Arguments forwarded to @p task.
	 */
	template <class Task, class... Args>
	void start(const thread_attributes& attr, Task&& task, Args&&... args)
		noexcept(std::is_nothrow_constructible_v<std::decay_t<Task>, Task&&> &&
			(std::is_nothrow_constructible_v<std::decay_t<Args>, Args&&> && ...))
	{
		auto invoker = [t = std::forward<Task>(task), ...a = std::forward<Args>(args)]() mutable noexcept {
			__detail::invoke_guarded("concurrency::thread", std::move(t), std::move(a)...);
		};
		_impl.start(attr, std::move(invoker));
	}

	/** @brief Blocks the calling thread until this thread finishes execution. */
	void join() noexcept {
		_impl.join();
	}

	/** @brief Returns `true` if this object represents an active joinable thread. */
	raze_nodiscard bool joinable() const noexcept {
		return _impl.joinable();
	}

	/** @brief Convenience wrapper returning `cpu_topology::hardware_concurrency()`. */
	raze_nodiscard static u32 hardware_concurrency() noexcept {
		return cpu_topology::hardware_concurrency();
	}

private:
	platform::os_thread _impl;
};

__RAZE_CONCURRENCY_NAMESPACE_END

