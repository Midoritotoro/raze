#pragma once

#include <src/raze/concurrency/platform/posix/ThreadThunk.h>
#include <src/raze/concurrency/platform/posix/ThreadAttr.h>
#include <src/raze/concurrency/platform/posix/ThreadControl.h>
#include <raze/concurrency/ThreadAttributes.h>

#if defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

#include <type_traits>
#include <utility>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

class posix_thread_backend {
public:
	posix_thread_backend() noexcept = default;

	~posix_thread_backend() noexcept {
		if (_joinable)
			join();
	}

	posix_thread_backend(const posix_thread_backend&) = delete;
	posix_thread_backend& operator=(const posix_thread_backend&) = delete;

	posix_thread_backend(posix_thread_backend&& other) noexcept
		: _handle(std::exchange(other._handle, pthread_t{})),
		  _joinable(std::exchange(other._joinable, false))
	{}

	posix_thread_backend& operator=(posix_thread_backend&& other) noexcept {
		if (this != &other) {
			if (_joinable)
				join();
			_handle   = std::exchange(other._handle, pthread_t{});
			_joinable = std::exchange(other._joinable, false);
		}
		return *this;
	}

	template <class F>
	void start(const thread_attributes& attr, F&& func)
		noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>)
	{
		static_assert(std::is_nothrow_invocable_v<std::decay_t<F>&>,
			"RAZE [POSIX]: thread entry point must be noexcept-invocable.");

		if (_joinable)
			join();

		auto thunk = make_posix_thunk([attr, f = std::forward<F>(func)]() mutable noexcept {
			posix_current_thread::apply_attributes(attr);
			f();
		});
		if (!thunk)
			__detail::fatal_error("POSIX", "allocation failed for thread context");

		posix_thread_attr pattr;
		pattr.set_stack_size(attr.stack_reserve);
		pattr.set_affinity(attr.core_affinity);

		const int res = ::pthread_create(
			&_handle,
			pattr.native_handle(),
			&raze_posix_thread_entry,
			static_cast<posix_thunk_base*>(thunk.get())
		);
		if (res != 0)
			__detail::fatal_error("POSIX", "pthread_create failed");

		thunk.release();
		_joinable = true;
	}

	void join() noexcept {
		if (!_joinable)
			return;
		if (posix_current_thread::is_current(_handle))
			__detail::fatal_error("POSIX", "thread cannot join itself");
		::pthread_join(_handle, nullptr);
		_handle   = pthread_t{};
		_joinable = false;
	}

	raze_nodiscard bool joinable() const noexcept {
		return _joinable;
	}

private:
	pthread_t _handle{};
	bool      _joinable = false;
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_unix) && !defined(raze_os_windows) && RAZE_HAS_THREADS

