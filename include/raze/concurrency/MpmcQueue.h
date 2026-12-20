#pragma once

#include <src/raze/concurrency/Config.h>
#include <algorithm>
#include <atomic>
#include <utility>

raze_disable_warning_msvc(4324)

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/MpmcQueue.h}
 * @brief Bounded lock-free multi-producer multi-consumer ring buffer (Vyukov algorithm).
 *
 * Each slot and producer/consumer cursor is cache-line padded to eliminate false sharing.
 * Used internally by `thread_pool` as its global injection queue.
 *
 * @tparam T Element type stored in the ring buffer (movable).
 * @tparam Capacity Fixed ring buffer capacity; must be a power of two `>= 2` (default `4096`).
 */
template <class T, sizetype Capacity = 4096>
class mpmc_queue {
	static_assert(Capacity >= 2, "Capacity must be >= 2.");
	static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2.");

	struct alignas((std::max)(cache_line_size, alignof(T))) node {
		std::atomic<sizetype> sequence;
		T data;
	};

public:
	/** @brief Initializes all slot sequence numbers for lock-free enqueue/dequeue. */
	mpmc_queue() noexcept {
		for (sizetype i = 0; i < Capacity; ++i)
			_buffer[i].sequence.store(i, std::memory_order_relaxed);
	}

	mpmc_queue(const mpmc_queue&) = delete;
	mpmc_queue& operator=(const mpmc_queue&) = delete;

	/**
	 * @brief Attempts to enqueue @p obj into the ring buffer without blocking.
	 * @tparam Obj Type assignable to `T`.
	 * @param obj Element moved/copied into the slot if space is available.
	 * @return `true` if enqueued, `false` if the queue is currently full.
	 */
	template <class Obj>
	raze_always_inline bool emplace(Obj&& obj) noexcept {
		node* n = nullptr;
		sizetype pos = _enqueue_pos.load(std::memory_order_relaxed);

		for (;;) {
			n = &_buffer[pos & (Capacity - 1)];
			const sizetype seq = n->sequence.load(std::memory_order_acquire);
			const intptr dif = static_cast<intptr>(seq - pos);

			if (dif == 0) {
				if (_enqueue_pos.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed))
					break;
			}
			else if (dif < 0) {
				return false;
			}
			else {
				pos = _enqueue_pos.load(std::memory_order_relaxed);
			}
		}

		n->data = std::forward<Obj>(obj);
		n->sequence.store(pos + 1, std::memory_order_release);
		return true;
	}

	raze_always_inline bool pop(T& val) noexcept {
		node* n = nullptr;
		sizetype pos = _dequeue_pos.load(std::memory_order_relaxed);

		for (;;) {
			n = &_buffer[pos & (Capacity - 1)];
			const sizetype seq = n->sequence.load(std::memory_order_acquire);
			const intptr dif = static_cast<intptr>(seq - (pos + 1));

			if (dif == 0) {
				if (_dequeue_pos.compare_exchange_weak(pos, pos + 1, std::memory_order_relaxed))
					break;
			}
			else if (dif < 0) {
				return false;
			}
			else {
				pos = _dequeue_pos.load(std::memory_order_relaxed);
			}
		}

		val = std::move(n->data);
		n->sequence.store(pos + Capacity, std::memory_order_release);
		return true;
	}

private:
	alignas(cache_line_size) node                  _buffer[Capacity];
	alignas(cache_line_size) std::atomic<sizetype> _enqueue_pos{ 0 };
	alignas(cache_line_size) std::atomic<sizetype> _dequeue_pos{ 0 };
};

__RAZE_CONCURRENCY_NAMESPACE_END

