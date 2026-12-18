#pragma once

#include <src/raze/concurrency/Config.h>
#include <atomic>
#include <ranges>
#include <utility>

raze_disable_warning_msvc(4324)

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

enum class steal_status : u8 {
	empty     = 0,
	success   = 1,
	contended = 2
};

template <class T, sizetype Capacity = 1024>
class work_stealing_deque {
	static_assert(Capacity >= 2, "Capacity must be >= 2.");
	static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2.");
	static constexpr sizetype mask = Capacity - 1;

public:
	work_stealing_deque() noexcept {
		for (sizetype i = 0; i < Capacity; ++i)
			_ready[i].store(0, std::memory_order_relaxed);
	}

	~work_stealing_deque() noexcept {
		const i64 b = _bottom.load(std::memory_order_relaxed);
		const i64 t = _top.load(std::memory_order_relaxed);
		for (i64 i = t; i < b; ++i) {
			const sizetype idx = static_cast<sizetype>(i) & mask;
			if (_ready[idx].load(std::memory_order_relaxed) != 0) {
				if constexpr (requires(T& x) { x.reset(); })
					_slots[idx].reset();
				_ready[idx].store(0, std::memory_order_relaxed);
			}
		}
	}

	work_stealing_deque(const work_stealing_deque&) = delete;
	work_stealing_deque& operator=(const work_stealing_deque&) = delete;

	raze_always_inline bool push(T&& task) noexcept {
		const i64 b = _bottom.load(std::memory_order_relaxed);
		const i64 t = _top.load(std::memory_order_acquire);
		if (b - t >= static_cast<i64>(Capacity))
			return false;

		const sizetype idx = static_cast<sizetype>(b) & mask;
		if (_ready[idx].load(std::memory_order_acquire) != 0)
			return false;

		_slots[idx] = std::move(task);
		_ready[idx].store(1, std::memory_order_release);
		_bottom.store(b + 1, std::memory_order_release);
		return true;
	}

	bool push_bulk(T* tasks, sizetype count) noexcept {
		if (count == 0)
			return true;
		if (count > Capacity)
			return false;

		const i64 b = _bottom.load(std::memory_order_relaxed);
		const i64 t = _top.load(std::memory_order_acquire);
		if (b - t > static_cast<i64>(Capacity - count))
			return false;

		for (sizetype i = 0; i < count; ++i) {
			const sizetype idx = static_cast<sizetype>(b + static_cast<i64>(i)) & mask;
			if (_ready[idx].load(std::memory_order_acquire) != 0)
				return false;
		}

		for (sizetype i = 0; i < count; ++i) {
			const sizetype idx = static_cast<sizetype>(b + static_cast<i64>(i)) & mask;
			_slots[idx] = std::move(tasks[i]);
			_ready[idx].store(1, std::memory_order_release);
		}
		_bottom.store(b + static_cast<i64>(count), std::memory_order_release);
		return true;
	}

	template <std::ranges::sized_range Range>
	bool push_bulk(Range&& tasks) noexcept {
		const sizetype count = std::ranges::size(tasks);
		if (count == 0)
			return true;
		if (count > Capacity)
			return false;

		const i64 b = _bottom.load(std::memory_order_relaxed);
		const i64 t = _top.load(std::memory_order_acquire);
		if (b - t > static_cast<i64>(Capacity - count))
			return false;

		for (sizetype i = 0; i < count; ++i) {
			const sizetype idx = static_cast<sizetype>(b + static_cast<i64>(i)) & mask;
			if (_ready[idx].load(std::memory_order_acquire) != 0)
				return false;
		}

		sizetype i = 0;
		for (auto&& task : tasks) {
			const sizetype idx = static_cast<sizetype>(b + static_cast<i64>(i)) & mask;
			_slots[idx] = std::move(task);
			_ready[idx].store(1, std::memory_order_release);
			++i;
		}
		_bottom.store(b + static_cast<i64>(i), std::memory_order_release);
		return i == count;
	}

	raze_always_inline bool pop(T& task) noexcept {
		const i64 b = _bottom.load(std::memory_order_relaxed) - 1;
		_bottom.store(b, std::memory_order_relaxed);
		std::atomic_thread_fence(std::memory_order_seq_cst);
		i64 t = _top.load(std::memory_order_relaxed);

		if (t <= b) {
			const sizetype idx = static_cast<sizetype>(b) & mask;
			if (t == b) {
				if (!_top.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed)) {
					_bottom.store(b + 1, std::memory_order_relaxed);
					return false;
				}
				_bottom.store(b + 1, std::memory_order_relaxed);
			}
			task = std::move(_slots[idx]);
			_ready[idx].store(0, std::memory_order_release);
			return true;
		}

		_bottom.store(b + 1, std::memory_order_relaxed);
		return false;
	}

	raze_always_inline steal_status try_steal(T& task) noexcept {
		i64 t = _top.load(std::memory_order_acquire);
		std::atomic_thread_fence(std::memory_order_seq_cst);
		const i64 b = _bottom.load(std::memory_order_acquire);
		if (t >= b)
			return steal_status::empty;

		const sizetype idx = static_cast<sizetype>(t) & mask;
		if (!_top.compare_exchange_strong(t, t + 1, std::memory_order_seq_cst, std::memory_order_relaxed))
			return steal_status::contended;

		task = std::move(_slots[idx]);
		_ready[idx].store(0, std::memory_order_release);
		return steal_status::success;
	}

	raze_always_inline bool steal(T& task) noexcept {
		return try_steal(task) == steal_status::success;
	}

private:
	alignas(cache_line_size) std::atomic<i64> _top{ 0 };
	alignas(cache_line_size) std::atomic<i64> _bottom{ 0 };
	alignas(cache_line_size) T                _slots[Capacity];
	alignas(cache_line_size) std::atomic<u8>  _ready[Capacity];
};

__RAZE_CONCURRENCY_NAMESPACE_END

