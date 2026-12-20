#pragma once

#include <src/raze/concurrency/Config.h>
#include <concepts>
#include <cstddef>
#include <cstring>
#include <new>
#include <type_traits>
#include <utility>

raze_disable_warning_msvc(4324)

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

/// @cond
enum class task_op : u8 {
	execute = 0,
	destroy = 1,
	move    = 2
};
/// @endcond

/**
 * @ingroup raze_concurrency
 * @razeheader{raze/concurrency/InlineTask.h}
 * @brief Cache-line-sized move-only type-erased callable with zero heap allocation (56-byte SBO).
 *
 * Designed for lock-free submission into `thread_pool`, `work_stealing_deque`, and `mpmc_queue`.
 * Total object size equals `cache_line_size` (64 bytes), leaving 56 bytes of 16-byte-aligned
 * inline storage alongside the dispatcher function pointer.
 *
 * ### Contracts
 * - `sizeof(std::decay_t<F>) <= 56` and `alignof(std::decay_t<F>) <= 16` (enforced via `static_assert`).
 * - Payload must be `noexcept`-invocable and either `noexcept`-move-constructible or trivially copyable.
 */
class alignas(cache_line_size) inline_task {
	static constexpr sizetype sbo_align = 16;
	static constexpr sizetype sbo_size  = cache_line_size - sizeof(void*);

	using dispatcher_fn = void (*)(void* src, void* dst, task_op op) noexcept;

public:
	/** @brief Constructs an empty task holding no callable. */
	inline_task() noexcept = default;

	/**
	 * @brief Wraps callable @p f inside the inline SBO buffer.
	 * @tparam F Move-constructible (or trivially copyable), `noexcept`-invocable callable fitting in 56 bytes.
	 * @param f Callable stored in-place without dynamic memory allocation.
	 */
	template <class F>
		requires(!std::same_as<std::decay_t<F>, inline_task>)
	inline_task(F&& f) noexcept(std::is_nothrow_constructible_v<std::decay_t<F>, F&&>) {
		using decayed_f = std::decay_t<F>;
		static_assert(sizeof(decayed_f) <= sbo_size,
			"RAZE: Task payload exceeds SBO capacity.");
		static_assert(alignof(decayed_f) <= sbo_align,
			"RAZE: Task payload alignment exceeds SBO alignment.");
		static_assert(std::is_nothrow_invocable_v<decayed_f&>,
			"RAZE: inline_task payload must be noexcept-invocable.");
		static_assert(std::is_nothrow_move_constructible_v<decayed_f> || std::is_trivially_copyable_v<decayed_f>,
			"RAZE: inline_task payload must be nothrow-movable or trivially copyable.");

		::new (static_cast<void*>(_storage)) decayed_f(std::forward<F>(f));
		_dispatcher = [](void* src, void* dst, task_op op) noexcept {
			auto* ptr = std::launder(reinterpret_cast<decayed_f*>(src));
			if (op == task_op::execute) {
				(*ptr)();
				if constexpr (!std::is_trivially_destructible_v<decayed_f>)
					ptr->~decayed_f();
			}
			else if (op == task_op::destroy) {
				if constexpr (!std::is_trivially_destructible_v<decayed_f>)
					ptr->~decayed_f();
			}
			else if (op == task_op::move) {
				if constexpr (std::is_trivially_copyable_v<decayed_f>) {
					std::memcpy(dst, src, sizeof(decayed_f));
				}
				else {
					::new (dst) decayed_f(std::move(*ptr));
					if constexpr (!std::is_trivially_destructible_v<decayed_f>)
						ptr->~decayed_f();
				}
			}
		};
	}

	~inline_task() noexcept {
		reset();
	}

	inline_task(inline_task&& other) noexcept {
		if (other._dispatcher) {
			_dispatcher = other._dispatcher;
			_dispatcher(other._storage, _storage, task_op::move);
			other._dispatcher = nullptr;
		}
	}

	inline_task& operator=(inline_task&& other) noexcept {
		if (this != &other) {
			reset();
			if (other._dispatcher) {
				_dispatcher = other._dispatcher;
				_dispatcher(other._storage, _storage, task_op::move);
				other._dispatcher = nullptr;
			}
		}
		return *this;
	}

	inline_task(const inline_task&) = delete;
	inline_task& operator=(const inline_task&) = delete;

	raze_always_inline void reset() noexcept {
		if (_dispatcher) {
			auto d = _dispatcher;
			_dispatcher = nullptr;
			d(_storage, nullptr, task_op::destroy);
		}
	}

	raze_always_inline void operator()() noexcept {
		if (_dispatcher) {
			auto d = _dispatcher;
			_dispatcher = nullptr;
			d(_storage, nullptr, task_op::execute);
		}
	}

	raze_nodiscard explicit operator bool() const noexcept {
		return _dispatcher != nullptr;
	}

private:
	alignas(sbo_align) std::byte _storage[sbo_size];
	dispatcher_fn _dispatcher = nullptr;
};

static_assert(sizeof(inline_task) == cache_line_size, "inline_task must fit in a single cache line.");

__RAZE_CONCURRENCY_NAMESPACE_END

