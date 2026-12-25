#pragma once

#include <src/raze/concurrency/Config.h>
#include <atomic>
#if RAZE_HAS_THREADS && !RAZE_HAS_ATOMIC_WAIT
#  include <condition_variable>
#  include <mutex>
#endif

raze_disable_warning_msvc(4324)

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

namespace __detail {

class thread_parker {
public:
	thread_parker() noexcept = default;
	thread_parker(const thread_parker&) = delete;
	thread_parker& operator=(const thread_parker&) = delete;

	raze_nodiscard raze_always_inline u32 prepare_wait() noexcept {
		const u32 ticket = _epoch.load(std::memory_order_seq_cst);
		_waiters.fetch_add(1, std::memory_order_seq_cst);
		std::atomic_thread_fence(std::memory_order_seq_cst);
		return ticket;
	}

	raze_always_inline void cancel_wait() noexcept {
		_waiters.fetch_sub(1, std::memory_order_seq_cst);
	}

	inline void commit_wait([[maybe_unused]] u32 ticket) noexcept {
#if RAZE_HAS_THREADS
#  if RAZE_HAS_ATOMIC_WAIT
		_epoch.wait(ticket, std::memory_order_acquire);
#  else
		{
			std::unique_lock<std::mutex> lock(_mutex);
			_cv.wait(lock, [this, ticket]() noexcept {
				return _epoch.load(std::memory_order_acquire) != ticket;
			});
		}
#  endif
#endif
		_waiters.fetch_sub(1, std::memory_order_seq_cst);
	}

	raze_always_inline void notify_one() noexcept {
		std::atomic_thread_fence(std::memory_order_seq_cst);
		if (_waiters.load(std::memory_order_relaxed) == 0)
			return;
		_epoch.fetch_add(1, std::memory_order_release);
		__wake_one();
	}

	raze_always_inline void notify_all() noexcept {
		std::atomic_thread_fence(std::memory_order_seq_cst);
		if (_waiters.load(std::memory_order_relaxed) == 0)
			return;
		_epoch.fetch_add(1, std::memory_order_release);
		__wake_all();
	}

	inline void notify_all_unconditional() noexcept {
		_epoch.fetch_add(1, std::memory_order_seq_cst);
		__wake_all();
	}

private:
	raze_always_inline void __wake_one() noexcept {
#if RAZE_HAS_THREADS
#  if RAZE_HAS_ATOMIC_WAIT
		_epoch.notify_one();
#  else
		std::lock_guard<std::mutex> lock(_mutex);
		_cv.notify_one();
#  endif
#endif
	}

	raze_always_inline void __wake_all() noexcept {
#if RAZE_HAS_THREADS
#  if RAZE_HAS_ATOMIC_WAIT
		_epoch.notify_all();
#  else
		std::lock_guard<std::mutex> lock(_mutex);
		_cv.notify_all();
#  endif
#endif
	}

	alignas(cache_line_size) std::atomic<u32> _epoch{ 0 };
	alignas(cache_line_size) std::atomic<u32> _waiters{ 0 };
#if RAZE_HAS_THREADS && !RAZE_HAS_ATOMIC_WAIT
	std::mutex              _mutex;
	std::condition_variable _cv;
#endif
};

} // namespace __detail

__RAZE_CONCURRENCY_NAMESPACE_END

