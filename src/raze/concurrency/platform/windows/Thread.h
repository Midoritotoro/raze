#pragma once

#include <src/raze/concurrency/platform/windows/Win32Api.h>
#include <src/raze/concurrency/platform/windows/UniqueHandle.h>
#include <src/raze/concurrency/platform/windows/ThreadControl.h>
#include <raze/concurrency/ThreadAttributes.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <memory>
#include <type_traits>
#include <utility>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

class win_thread_backend {
public:
	win_thread_backend() noexcept = default;

	~win_thread_backend() noexcept {
		if (_joinable)
			join();
	}

	win_thread_backend(const win_thread_backend&) = delete;
	win_thread_backend& operator=(const win_thread_backend&) = delete;

	win_thread_backend(win_thread_backend&& other) noexcept
		: _handle(std::move(other._handle)),
		  _id(std::exchange(other._id, 0)),
		  _joinable(std::exchange(other._joinable, false))
	{}

	win_thread_backend& operator=(win_thread_backend&& other) noexcept {
		if (this != &other) {
			if (_joinable)
				join();
			_handle   = std::move(other._handle);
			_id       = std::exchange(other._id, 0);
			_joinable = std::exchange(other._joinable, false);
		}
		return *this;
	}

	template <class F>
	void start(const thread_attributes& attr, F&& func)
		noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>)
	{
		using decayed_f = std::decay_t<F>;
		static_assert(std::is_nothrow_invocable_v<decayed_f&>,
			"RAZE [Windows]: thread entry point must be noexcept-invocable.");

		if (_joinable)
			join();

		auto payload = std::unique_ptr<decayed_f>(new (std::nothrow) decayed_f(std::forward<F>(func)));
		if (!payload)
			__detail::fatal_error("Windows", "allocation failed for thread context");

		const unsigned int stack_sz = win_thread_control::resolve_stack_size(attr.stack_reserve);

		unsigned int thread_id = 0;
		const uintptr raw = ::_beginthreadex(
			nullptr,
			stack_sz,
			&win_thread_backend::__trampoline<decayed_f>,
			payload.get(),
			__win_detail::create_suspended,
			&thread_id
		);

		unique_win_handle created(reinterpret_cast<void*>(raw));
		if (!created.is_valid())
			__detail::fatal_error("Windows", "_beginthreadex failed");

		payload.release();
		_handle   = std::move(created);
		_id       = thread_id;
		_joinable = true;

		win_thread_control::apply_attributes(_handle.get(), attr);

		if (::ResumeThread(_handle.get()) == __win_detail::resume_failed)
			__detail::fatal_error("Windows", "ResumeThread failed");
	}

	void join() noexcept {
		if (!_joinable)
			return;
		if (win_thread_control::current_thread_id() == _id)
			__detail::fatal_error("Windows", "thread cannot join itself");
		if (_handle.is_valid()) {
			::WaitForSingleObject(_handle.get(), __win_detail::wait_infinite);
			_handle.reset();
		}
		_id       = 0;
		_joinable = false;
	}

	raze_nodiscard bool joinable() const noexcept {
		return _joinable;
	}

private:
	template <class DecayedF>
	static unsigned int __stdcall __trampoline(void* raw) noexcept {
		std::unique_ptr<DecayedF> f(static_cast<DecayedF*>(raw));
		(*f)();
		return 0;
	}

	unique_win_handle _handle{};
	unsigned int      _id       = 0;
	bool              _joinable = false;
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

