#pragma once

#include <src/raze/concurrency/Config.h>
#include <raze/concurrency/ThreadAttributes.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <process.h>
#include <algorithm>
#include <limits>
#include <memory>
#include <type_traits>
#include <utility>
#include <vector>

#if !defined(_WINBASE_)
using raze_win_ulong_ptr = std::conditional_t<sizeof(void*) == 8, unsigned long long, unsigned long>;
#  if !defined(_APISETHANDLE_)
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
#  endif
#  if !defined(_PROCESSTHREADSAPI_H_)
extern "C" __declspec(dllimport) void* __stdcall GetCurrentProcess(void);
extern "C" __declspec(dllimport) unsigned long __stdcall ResumeThread(void*);
extern "C" __declspec(dllimport) int __stdcall SetThreadPriority(void*, int);
#  endif
#  if !defined(_WINBASE_)
extern "C" __declspec(dllimport) int __stdcall GetProcessAffinityMask(void*, raze_win_ulong_ptr*, raze_win_ulong_ptr*);
extern "C" __declspec(dllimport) raze_win_ulong_ptr __stdcall SetThreadAffinityMask(void*, raze_win_ulong_ptr);
#  endif
#  if !defined(_SYNCHAPI_H_)
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void*, unsigned long);
#  endif
#else
using raze_win_ulong_ptr = DWORD_PTR;
#endif

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

namespace __win_detail {

constexpr inline unsigned int  create_suspended              = 0x00000004u;
constexpr inline unsigned long wait_infinite                 = 0xFFFFFFFFul;
constexpr inline unsigned long resume_failed                 = 0xFFFFFFFFul;
constexpr inline int           thread_priority_above_normal  = 1;

raze_always_inline void* invalid_handle_value() noexcept {
	return reinterpret_cast<void*>(static_cast<intptr>(-1));
}

} // namespace __win_detail

class unique_win_handle {
public:
	unique_win_handle() noexcept = default;

	explicit unique_win_handle(void* handle) noexcept
		: _handle(handle)
	{}

	~unique_win_handle() noexcept {
		reset();
	}

	unique_win_handle(const unique_win_handle&) = delete;
	unique_win_handle& operator=(const unique_win_handle&) = delete;

	unique_win_handle(unique_win_handle&& other) noexcept
		: _handle(std::exchange(other._handle, nullptr))
	{}

	unique_win_handle& operator=(unique_win_handle&& other) noexcept {
		if (this != &other)
			reset(other.release());
		return *this;
	}

	raze_nodiscard bool is_valid() const noexcept {
		return _handle != nullptr && _handle != __win_detail::invalid_handle_value();
	}

	raze_nodiscard void* get() const noexcept {
		return _handle;
	}

	void* release() noexcept {
		return std::exchange(_handle, nullptr);
	}

	void reset(void* new_handle = nullptr) noexcept {
		if (is_valid())
			::CloseHandle(_handle);
		_handle = new_handle;
	}

private:
	void* _handle = nullptr;
};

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

		unsigned int stack_sz = 0;
		if (attr.stack_reserve > 0) {
			constexpr sizetype max_u = (std::numeric_limits<unsigned int>::max)();
			stack_sz = static_cast<unsigned int>((std::min)(attr.stack_reserve, max_u));
		}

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

		__apply_attributes(attr);

		if (::ResumeThread(_handle.get()) == __win_detail::resume_failed)
			__detail::fatal_error("Windows", "ResumeThread failed");
	}

	void join() noexcept {
		if (!_joinable)
			return;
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
	void __apply_attributes(const thread_attributes& attr) noexcept {
		if (attr.priority == thread_priority::high)
			::SetThreadPriority(_handle.get(), __win_detail::thread_priority_above_normal);

		if (attr.core_affinity >= 0 && attr.core_affinity < static_cast<i32>(sizeof(raze_win_ulong_ptr) * 8)) {
			raze_win_ulong_ptr proc_mask = 0;
			raze_win_ulong_ptr sys_mask  = 0;
			if (::GetProcessAffinityMask(::GetCurrentProcess(), &proc_mask, &sys_mask)) {
				const raze_win_ulong_ptr thread_mask = static_cast<raze_win_ulong_ptr>(1) << attr.core_affinity;
				if ((proc_mask & thread_mask) != 0)
					::SetThreadAffinityMask(_handle.get(), thread_mask);
			}
		}
	}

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

struct win_cpu_topology {
	static std::vector<i32> available_cores() {
		std::vector<i32> cores;
		raze_win_ulong_ptr proc_mask = 0;
		raze_win_ulong_ptr sys_mask  = 0;
		if (::GetProcessAffinityMask(::GetCurrentProcess(), &proc_mask, &sys_mask)) {
			constexpr i32 max_bits = static_cast<i32>(sizeof(raze_win_ulong_ptr) * 8);
			for (i32 c = 0; c < max_bits; ++c) {
				if ((proc_mask & (static_cast<raze_win_ulong_ptr>(1) << c)) != 0)
					cores.push_back(c);
			}
		}
		return cores;
	}
};

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

