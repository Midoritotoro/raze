#pragma once

#include <src/raze/concurrency/platform/windows/Win32Api.h>

#if defined(raze_os_windows) && RAZE_HAS_THREADS

#include <utility>

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_BEGIN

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

__RAZE_CONCURRENCY_PLATFORM_NAMESPACE_END

#endif // defined(raze_os_windows) && RAZE_HAS_THREADS

