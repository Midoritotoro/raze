#pragma once

#include <src/raze/concurrency/Config.h>
#include <atomic>
#if RAZE_HAS_THREADS
#  include <condition_variable>
#  include <mutex>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

class spin_latch {
public:
	explicit spin_latch(sizetype count) noexcept
		: _remaining(count)
	{}

	spin_latch(const spin_latch&) = delete;
	spin_latch& operator=(const spin_latch&) = delete;

	raze_always_inline void count_down() noexcept {
		_remaining.fetch_sub(1, std::memory_order_release);
	}

	raze_nodiscard raze_always_inline bool try_wait() const noexcept {
		return _remaining.load(std::memory_order_acquire) == 0;
	}

private:
	std::atomic<sizetype> _remaining;
};

class blocking_latch {
public:
	explicit blocking_latch(sizetype count) noexcept
		: _remaining(count)
	{}

	blocking_latch(const blocking_latch&) = delete;
	blocking_latch& operator=(const blocking_latch&) = delete;

	void count_down() noexcept {
#if RAZE_HAS_THREADS
		std::lock_guard<std::mutex> lock(_mutex);
		if (_remaining > 0 && --_remaining == 0)
			_cv.notify_all();
#else
		if (_remaining > 0)
			--_remaining;
#endif
	}

	void wait() noexcept {
#if RAZE_HAS_THREADS
		std::unique_lock<std::mutex> lock(_mutex);
		_cv.wait(lock, [this]() noexcept { return _remaining == 0; });
#endif
	}

private:
#if RAZE_HAS_THREADS
	std::mutex              _mutex;
	std::condition_variable _cv;
#endif
	sizetype _remaining;
};

__RAZE_CONCURRENCY_NAMESPACE_END

