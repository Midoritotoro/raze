#pragma once

#include <src/raze/concurrency/Config.h>
#include <raze/concurrency/ThreadAttributes.h>

#include <exception>
#include <utility>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

class std_thread_backend {
public:
	std_thread_backend() noexcept = default;

	~std_thread_backend() noexcept {
#if RAZE_HAS_THREADS
		if (_thread.joinable())
			join();
#endif
	}

	std_thread_backend(const std_thread_backend&) = delete;
	std_thread_backend& operator=(const std_thread_backend&) = delete;

	std_thread_backend(std_thread_backend&&) noexcept = default;

	std_thread_backend& operator=(std_thread_backend&& other) noexcept {
		if (this != &other) {
#if RAZE_HAS_THREADS
			if (_thread.joinable())
				join();
			_thread = std::move(other._thread);
#endif
		}
		return *this;
	}

	template <class F>
	void start(const thread_attributes&, F&& func) noexcept {
#if RAZE_HAS_THREADS
		if (_thread.joinable())
			join();
		try {
			_thread = std::thread(std::forward<F>(func));
		}
		catch (const std::exception& e) {
			__detail::fatal_error("std_thread_backend::start", e.what());
		}
		catch (...) {
			__detail::fatal_error("std_thread_backend::start", "unknown exception constructing std::thread");
		}
#else
		auto f = std::forward<F>(func);
		f();
#endif
	}

	void join() noexcept {
#if RAZE_HAS_THREADS
		if (_thread.joinable()) {
			try {
				_thread.join();
			}
			catch (const std::exception& e) {
				__detail::fatal_error("std_thread_backend::join", e.what());
			}
			catch (...) {
				__detail::fatal_error("std_thread_backend::join", "unknown exception during join");
			}
		}
#endif
	}

	raze_nodiscard bool joinable() const noexcept {
#if RAZE_HAS_THREADS
		return _thread.joinable();
#else
		return false;
#endif
	}

private:
#if RAZE_HAS_THREADS
	std::thread _thread;
#endif
};

struct std_cpu_topology {
	static std::vector<i32> available_cores() {
		return {};
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

