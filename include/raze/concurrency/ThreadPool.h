#pragma once

#include <src/raze/concurrency/Config.h>
#include <src/raze/concurrency/SpinBackoff.h>
#include <src/raze/concurrency/ThreadParker.h>
#include <raze/concurrency/InlineTask.h>
#include <raze/concurrency/MpmcQueue.h>
#include <raze/concurrency/Thread.h>
#include <raze/concurrency/WorkStealingDeque.h>

#include <atomic>
#include <exception>
#include <memory>
#include <ranges>
#include <utility>
#include <vector>

#if RAZE_HAS_THREADS
#  include <thread>
#endif

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/// @cond
namespace __detail {

struct pool_tls_slot {
	void* owner = nullptr;
	i32   id    = -1;
};

} // namespace __detail
/// @endcond

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/ThreadPool.h}
 * @brief Cross-platform work-stealing thread pool backing `raze::options::par` and custom tasks.
 *
 * Architecture:
 * - Each worker owns a bounded Chase-Lev `work_stealing_deque<inline_task, 1024>` (LIFO local pop,
 *   FIFO random-victim stealing).
 * - External producers submit into a bounded lock-free `mpmc_queue<inline_task, 4096>` inject queue.
 * - Idle workers spin briefly, yield, and then park via a Dekker-synchronized `thread_parker`
 *   (C++20 `std::atomic::wait` where supported, mutex/condition_variable fallback otherwise).
 * - When a queue fills up, producers apply cooperative helping (`try_execute_one()`) up to a
 *   bounded recursion depth to prevent deadlock under nested submissions.
 *
 * When compiled with `-DRAZE_NO_THREADS`, `thread_pool` runs submitted tasks inline on the calling
 * thread and reports `thread_count() == 1`.
 *
 * @see @ref concurrency_guide
 */
class thread_pool {
	static constexpr i32      max_help_depth = 64;
	static constexpr sizetype deque_capacity = 1024;
	static constexpr sizetype queue_capacity = 4096;

public:
	/**
	 * @brief Constructs a pool with @p threads worker threads.
	 * @param threads Worker count (`0` selects `cpu_topology::hardware_concurrency()`).
	 */
	explicit thread_pool(sizetype threads = 0) noexcept
#if RAZE_HAS_THREADS
		: _thread_count(threads == 0 ? static_cast<sizetype>(cpu_topology::hardware_concurrency()) : threads)
#else
		: _thread_count(1)
#endif
	{
#if RAZE_HAS_THREADS
#  if defined(__cpp_exceptions) || defined(_CPPUNWIND)
		try {
#  endif
			_inject_queue = std::make_unique<mpmc_queue<inline_task, queue_capacity>>();

			_queues.reserve(_thread_count);
			for (sizetype i = 0; i < _thread_count; ++i)
				_queues.push_back(std::make_unique<work_stealing_deque<inline_task, deque_capacity>>());

			_workers.resize(_thread_count);
			const auto available_cores = cpu_topology::available_cores();
			const bool use_affinity    = !available_cores.empty();

			for (sizetype i = 0; i < _thread_count; ++i) {
				thread_attributes attr;
				attr.stack_reserve = 0;
				attr.priority      = thread_priority::normal;
				attr.core_affinity = use_affinity
					? available_cores[i % available_cores.size()]
					: -1;

				_workers[i].start(attr, [this, i]() noexcept {
					_tls_slot.owner = this;
					_tls_slot.id    = static_cast<i32>(i);
					_tls_rand_state ^= static_cast<u32>(i + 1717);
					if (_tls_rand_state == 0)
						_tls_rand_state = 0x9E3779B9u;
					__worker_loop(i);
				});
			}
#  if defined(__cpp_exceptions) || defined(_CPPUNWIND)
		}
		catch (const std::exception& e) {
			__detail::fatal_error("thread_pool::thread_pool", e.what());
		}
		catch (...) {
			__detail::fatal_error("thread_pool::thread_pool", "unknown exception during pool initialization");
		}
#  endif
#else
		(void)threads;
#endif
	}

	~thread_pool() noexcept {
#if RAZE_HAS_THREADS
		_stop_flag.store(true, std::memory_order_seq_cst);
		_parker.notify_all_unconditional();
		for (auto& w : _workers)
			w.join();
#endif
	}

	thread_pool(const thread_pool&) = delete;
	thread_pool& operator=(const thread_pool&) = delete;
	thread_pool(thread_pool&&) = delete;
	thread_pool& operator=(thread_pool&&) = delete;

	/**
	 * @brief Submits a single `inline_task` for asynchronous execution.
	 *
	 * Workers push to their local deque first (falling back to the inject queue); external threads
	 * push directly to the inject queue. Applies backpressure with cooperative helping if full.
	 *
	 * @param task Move-only task fitting within `inline_task`'s 56-byte SBO buffer.
	 */
	void submit(inline_task task) noexcept {
#if RAZE_HAS_THREADS
		++_tls_submit_depth;
		struct depth_guard {
			~depth_guard() noexcept { --_tls_submit_depth; }
		} guard;

		const bool can_help = _tls_submit_depth <= max_help_depth;
		const i32  id       = __local_id();

		if (id != -1) {
			if (_queues[id]->push(std::move(task)) || _inject_queue->emplace(std::move(task))) {
				_parker.notify_one();
				return;
			}
			__push_with_backpressure([&]() noexcept {
				return _queues[id]->push(std::move(task)) || _inject_queue->emplace(std::move(task));
			}, can_help);
			_parker.notify_one();
		}
		else {
			__push_with_backpressure([&]() noexcept {
				return _inject_queue->emplace(std::move(task));
			}, can_help);
			_parker.notify_one();
		}
#else
		task();
#endif
	}

	/**
	 * @brief Submits a contiguous array of @p count tasks and wakes waiting workers.
	 * @param tasks Pointer to the first `inline_task` (moved out during submission).
	 * @param count Number of tasks to submit.
	 */
	raze_never_inline void submit_bulk(inline_task* tasks, sizetype count) noexcept {
#if RAZE_HAS_THREADS
		if (count == 0)
			return;

		++_tls_submit_depth;
		struct depth_guard {
			~depth_guard() noexcept { --_tls_submit_depth; }
		} guard;

		const bool can_help = _tls_submit_depth <= max_help_depth;
		const i32  id       = __local_id();

		if (id != -1) {
			if (_queues[id]->push_bulk(tasks, count)) {
				_parker.notify_all();
				return;
			}
			for (sizetype i = 0; i < count; ++i) {
				__push_with_backpressure([&]() noexcept {
					return _queues[id]->push(std::move(tasks[i])) || _inject_queue->emplace(std::move(tasks[i]));
				}, can_help);
				_parker.notify_one();
			}
		}
		else {
			for (sizetype i = 0; i < count; ++i) {
				__push_with_backpressure([&]() noexcept {
					return _inject_queue->emplace(std::move(tasks[i]));
				}, can_help);
			}
			_parker.notify_all();
		}
#else
		for (sizetype i = 0; i < count; ++i)
			tasks[i]();
#endif
	}

	/**
	 * @brief Submits all tasks from a `std::ranges::sized_range` of `inline_task` objects.
	 * @tparam Range Sized range whose elements are movable into `inline_task`.
	 * @param tasks Range of tasks to enqueue.
	 */
	template <std::ranges::sized_range Range>
	void submit_bulk(Range&& tasks) noexcept {
		if constexpr (std::ranges::contiguous_range<Range> &&
			std::same_as<std::ranges::range_value_t<Range>, inline_task>)
		{
			submit_bulk(std::ranges::data(tasks), std::ranges::size(tasks));
		}
		else {
#if RAZE_HAS_THREADS
			const sizetype count = std::ranges::size(tasks);
			if (count == 0)
				return;

			++_tls_submit_depth;
			struct depth_guard {
				~depth_guard() noexcept { --_tls_submit_depth; }
			} guard;

			const bool can_help = _tls_submit_depth <= max_help_depth;
			const i32  id       = __local_id();

			if (id != -1) {
				if (_queues[id]->push_bulk(std::forward<Range>(tasks))) {
					_parker.notify_all();
					return;
				}
				for (auto&& task : tasks) {
					__push_with_backpressure([&]() noexcept {
						return _queues[id]->push(std::move(task)) || _inject_queue->emplace(std::move(task));
					}, can_help);
					_parker.notify_one();
				}
			}
			else {
				for (auto&& task : tasks) {
					__push_with_backpressure([&]() noexcept {
						return _inject_queue->emplace(std::move(task));
					}, can_help);
				}
				_parker.notify_all();
			}
#else
			for (auto&& task : tasks)
				task();
#endif
		}
	}

	/**
	 * @brief Attempts to pop or steal and execute one pending task on the calling thread.
	 *
	 * Ideal for cooperative waiting loops paired with `spin_latch::try_wait()`.
	 *
	 * @return `true` if a task was executed, `false` if no task was immediately available.
	 */
	raze_never_inline bool try_execute_one() noexcept {
#if RAZE_HAS_THREADS
		inline_task task;
		const i32 id = __local_id();
		if (__try_pop_any(id, task) == __pop_status::success) {
			task();
			return true;
		}
#endif
		return false;
	}

	/** @brief Returns the number of worker threads owned by this pool (`1` under `RAZE_NO_THREADS`). */
	raze_nodiscard raze_always_inline sizetype thread_count() const noexcept {
		return _thread_count;
	}

	/**
	 * @brief Returns the process-wide default thread pool used by `raze::options::par`.
	 *
	 * @note On Windows, the singleton is intentionally heap-allocated and leaked at process exit
	 *       to avoid deadlocks with the OS Loader Lock during `ExitProcess`.
	 */
	raze_never_inline static thread_pool& default_pool() noexcept {
#if defined(raze_os_windows) && RAZE_HAS_THREADS
		// Intentionally leaked on Win32 to avoid ExitProcess / Loader-Lock deadlock.
		static thread_pool* instance = new thread_pool();
		return *instance;
#else
		static thread_pool instance;
		return instance;
#endif
	}

private:
#if RAZE_HAS_THREADS
	enum class __pop_status : u8 {
		empty     = 0,
		success   = 1,
		contended = 2
	};

	raze_nodiscard raze_always_inline i32 __local_id() const noexcept {
		return (_tls_slot.owner == this) ? _tls_slot.id : -1;
	}

	raze_always_inline __pop_status __try_pop_any(i32 id, inline_task& task) noexcept {
		if (id != -1 && _queues[id]->pop(task))
			return __pop_status::success;
		if (_inject_queue->pop(task))
			return __pop_status::success;
		return __try_steal(id, task);
	}

	raze_never_inline __pop_status __try_steal(i32 id, inline_task& task) noexcept {
		const sizetype start_idx = __detail::fast_rand(_tls_rand_state) % _thread_count;
		bool any_contended = false;

		for (i32 attempt = 0; attempt < 3; ++attempt) {
			bool contended = false;
			for (sizetype i = 0; i < _thread_count; ++i) {
				const sizetype victim = (start_idx + i) % _thread_count;
				if (id < 0 || victim != static_cast<sizetype>(id)) {
					const steal_status st = _queues[victim]->try_steal(task);
					if (st == steal_status::success)
						return __pop_status::success;
					if (st == steal_status::contended) {
						contended = true;
						any_contended = true;
					}
				}
			}
			if (!contended)
				break;
			cpu_pause();
		}
		return any_contended ? __pop_status::contended : __pop_status::empty;
	}

	template <class TryPush>
	void __push_with_backpressure(TryPush&& try_push, bool can_help) noexcept {
		__detail::spin_backoff backoff;
		bool woke = false;

		while (!try_push()) {
			if (!woke) {
				_parker.notify_all();
				woke = true;
			}
			if (can_help && try_execute_one()) {
				backoff.reset();
				continue;
			}
			backoff.pause_or_yield();
		}
	}

	void __worker_loop(sizetype id) noexcept {
		inline_task task;
		i32 idle_count = 0;
		const i32 my_id = static_cast<i32>(id);

		for (;;) {
			if (__try_pop_any(my_id, task) == __pop_status::success) {
				task();
				idle_count = 0;
				continue;
			}

			if (_stop_flag.load(std::memory_order_acquire)) {
				while (__try_pop_any(my_id, task) == __pop_status::success)
					task();
				break;
			}

			if (idle_count < 64) {
				cpu_pause();
				++idle_count;
			}
			else if (idle_count < 128) {
				std::this_thread::yield();
				++idle_count;
			}
			else {
				const u32 ticket = _parker.prepare_wait();

				const __pop_status st = __try_pop_any(my_id, task);
				if (st == __pop_status::success) {
					_parker.cancel_wait();
					task();
					idle_count = 0;
					continue;
				}
				if (st == __pop_status::contended) {
					_parker.cancel_wait();
					cpu_pause();
					idle_count = 0;
					continue;
				}
				if (_stop_flag.load(std::memory_order_seq_cst)) {
					_parker.cancel_wait();
					continue;
				}

				_parker.commit_wait(ticket);
				idle_count = 0;
			}
		}
	}

	std::vector<std::unique_ptr<work_stealing_deque<inline_task, deque_capacity>>> _queues;
	std::unique_ptr<mpmc_queue<inline_task, queue_capacity>>                       _inject_queue;
	std::vector<thread>                                                            _workers;
	std::atomic<bool>                                                              _stop_flag{ false };
	__detail::thread_parker                                                        _parker;

	static inline thread_local __detail::pool_tls_slot _tls_slot{};
	static inline thread_local u32      _tls_rand_state   = 0x87654321u;
	static inline thread_local i32      _tls_submit_depth = 0;
#endif

	const sizetype _thread_count;
};

__RAZE_CONCURRENCY_NAMESPACE_END
