#pragma once

#include <src/raze/concurrency/Config.h>
#include <algorithm>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

raze_disable_warning_msvc(4324)

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

template <class T>
struct alignas((std::max)(cache_line_size, alignof(T))) padded_slot {
	union {
		T _value;
	};
	bool _has_value = false;

	padded_slot() noexcept
		: _has_value(false)
	{}

	~padded_slot() noexcept {
		if (_has_value)
			_value.~T();
	}

	padded_slot(const padded_slot&) = delete;
	padded_slot& operator=(const padded_slot&) = delete;
	padded_slot(padded_slot&&) = delete;
	padded_slot& operator=(padded_slot&&) = delete;

	template <class... Args>
	void emplace(Args&&... args) noexcept(std::is_nothrow_constructible_v<T, Args...>) {
		if (_has_value) {
			_value.~T();
			_has_value = false;
		}
		::new (static_cast<void*>(std::addressof(_value))) T(std::forward<Args>(args)...);
		_has_value = true;
	}

	raze_nodiscard raze_always_inline bool has_value() const noexcept {
		return _has_value;
	}

	raze_nodiscard raze_always_inline T& value() noexcept {
		return _value;
	}
};

__RAZE_CONCURRENCY_NAMESPACE_END

