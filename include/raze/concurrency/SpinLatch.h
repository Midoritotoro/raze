#pragma once

#include <src/raze/concurrency/Config.h>
#include <atomic>
#if RAZE_HAS_THREADS
#  include <condition_variable>
#  include <mutex>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/SpinLatch.h}
 * @brief Lightweight single-use lock-free latch suitable for cooperative spinning wait loops.
 *
 * Typically paired with `thread_pool::try_execute_one()` so the waiting thread helps drain
 * queued tasks until `try_wait()` returns `true`.
 */
class spin_latch {
public:
	/**
	 * @brief Constructs a latch expecting @p count calls to `count_down()`.
	 * @param count Initial remaining event count.
	 */
	explicit spin_latch(sizetype count) noexcept
		: _remaining(count)
	{}

	spin_latch(const spin_latch&) = delete;
	spin_latch& operator=(const spin_latch&) = delete;

	/** @brief Atomically decrements the remaining count with release semantics. */
	raze_always_inline void count_down() noexcept {
		_remaining.fetch_sub(1, std::memory_order_release);
	}

	/**
	 * @brief Checks whether the latch counter has reached zero (acquire semantics).
	 * @return `true` if all expected `count_down()` calls have completed.
	 */
	raze_nodiscard raze_always_inline bool try_wait() const noexcept {
		return _remaining.load(std::memory_order_acquire) == 0;
	}

private:
	alignas(cache_line_size) std::atomic<sizetype> _remaining;
};

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/SpinLatch.h}
 * @brief Single-use blocking latch backed by `std::mutex` and `std::condition_variable`.
 *
 * Prefer over `spin_latch` when the waiting thread should sleep instead of spinning or helping.
 * Degrades cleanly to a single-threaded counter when `RAZE_NO_THREADS` is defined.
 */
class blocking_latch {
public:
	/**
	 * @brief Constructs a blocking latch expecting @p count calls to `count_down()`.
	 * @param count Initial remaining event count.
	 */
	explicit blocking_latch(sizetype count) noexcept
		: _remaining(count)
	{}

	blocking_latch(const blocking_latch&) = delete;
	blocking_latch& operator=(const blocking_latch&) = delete;

	/** @brief Decrements the counter and wakes all waiters when it reaches zero. */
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

	/** @brief Blocks until the remaining counter reaches zero. */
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

