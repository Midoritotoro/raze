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

struct cpu_topology {
	raze_nodiscard static u32 hardware_concurrency() noexcept {
#if RAZE_HAS_THREADS
		const unsigned int n = std::thread::hardware_concurrency();
		return n == 0 ? 1u : static_cast<u32>(n);
#else
		return 1u;
#endif
	}

	raze_nodiscard static std::vector<i32> available_cores() {
		return platform::os_cpu_topology::available_cores();
	}
};

class thread final {
public:
	thread() noexcept = default;
	thread(thread&&) noexcept = default;
	thread& operator=(thread&&) noexcept = default;
	thread(const thread&) = delete;
	thread& operator=(const thread&) = delete;
	~thread() noexcept = default;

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

	void join() noexcept {
		_impl.join();
	}

	raze_nodiscard bool joinable() const noexcept {
		return _impl.joinable();
	}

	raze_nodiscard static u32 hardware_concurrency() noexcept {
		return cpu_topology::hardware_concurrency();
	}

private:
	platform::os_thread _impl;
};

__RAZE_CONCURRENCY_NAMESPACE_END

