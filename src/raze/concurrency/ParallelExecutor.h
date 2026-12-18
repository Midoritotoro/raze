#pragma once

#include <src/raze/concurrency/Config.h>
#include <src/raze/concurrency/ChunkPartitioner.h>
#include <src/raze/concurrency/PaddedSlot.h>
#include <src/raze/concurrency/RangeAliasing.h>
#include <src/raze/concurrency/SpinBackoff.h>
#include <raze/concurrency/SpinLatch.h>
#include <raze/concurrency/ThreadPool.h>

#include <algorithm>
#include <atomic>
#include <cstddef>
#include <functional>
#include <memory>
#include <new>
#include <type_traits>
#include <utility>

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

struct parallel_desc {
	sizetype requested_threads;
	sizetype grain;
	sizetype elem_size;
	sizetype align_bytes;
};

using map_fn_t = void (*)(void* ctx, sizetype offset, sizetype count) noexcept;

template <sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes>
struct parallel_config {
	static constexpr sizetype grain = (ReqGrain > 0) ? ReqGrain : sizetype{ 2048 };
	static constexpr parallel_desc value{ ReqThreads, grain, ElemSize, AlignBytes };
};

__RAZE_CONCURRENCY_NAMESPACE_END

namespace raze::par {

template <sizetype ElemSize>
inline constexpr concurrency::parallel_desc cfg{ 0, 2048, ElemSize, 1 };

template <sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes>
inline constexpr concurrency::parallel_desc cfg_ex{
	ReqThreads,
	(ReqGrain > 0) ? ReqGrain : sizetype{ 2048 },
	ElemSize,
	AlignBytes
};

template <sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes>
constexpr raze_always_inline const concurrency::parallel_desc* select_cfg() noexcept {
	constexpr sizetype eff_grain = (ReqGrain > 0) ? ReqGrain : sizetype{ 2048 };
	if constexpr (ReqThreads == 0 && eff_grain == 2048 && AlignBytes == 1)
		return &cfg<ElemSize>;
	else
		return &cfg_ex<ReqThreads, ReqGrain, ElemSize, AlignBytes>;
}

} // namespace raze::par

__RAZE_CONCURRENCY_NAMESPACE_BEGIN

struct parallel_executor {
	using chunk_fn_t = void (*)(void* ctx, sizetype worker_idx, sizetype offset, sizetype count) noexcept;

	struct __parallel_plan {
		thread_pool*   pool         = nullptr;
		chunk_geometry geom{};
		sizetype       worker_count = 0;
	};

	struct __shared_range_state {
		chunk_fn_t fn;
		void*      ctx;
		sizetype   total_size;
		sizetype   chunk_size;
		sizetype   num_chunks;
		alignas(cache_line_size) std::atomic<sizetype> next_chunk{ 0 };
		spin_latch latch;

		__shared_range_state(
			chunk_fn_t fn_,
			void*      ctx_,
			sizetype   total_size_,
			sizetype   chunk_size_,
			sizetype   num_chunks_,
			sizetype   remote_workers
		) noexcept
			: fn(fn_)
			, ctx(ctx_)
			, total_size(total_size_)
			, chunk_size(chunk_size_)
			, num_chunks(num_chunks_)
			, latch(remote_workers)
		{}

		raze_never_inline void run_worker(sizetype worker_idx) noexcept {
			for (;;) {
				const sizetype c = next_chunk.fetch_add(1, std::memory_order_relaxed);
				if (c >= num_chunks)
					break;
				const sizetype offset = c * chunk_size;
				const sizetype count  = (std::min)(chunk_size, total_size - offset);
				fn(ctx, worker_idx, offset, count);
			}
		}
	};

	template <class T>
	class __slot_buffer {
		static constexpr sizetype stack_cap = (sizeof(padded_slot<T>) <= 128) ? sizetype{ 32 } : sizetype{ 0 };
		static constexpr sizetype storage_bytes = (stack_cap > 0) ? (stack_cap * sizeof(padded_slot<T>)) : sizetype{ 1 };

	public:
		explicit __slot_buffer(sizetype count) noexcept
			: _count(count)
		{
			if constexpr (stack_cap > 0) {
				if (count <= stack_cap) {
					_data = std::launder(reinterpret_cast<padded_slot<T>*>(_stack));
					for (sizetype i = 0; i < count; ++i)
						::new (static_cast<void*>(_data + i)) padded_slot<T>();
					_on_stack = true;
					return;
				}
			}
			_heap.reset(new (std::nothrow) padded_slot<T>[count]);
			if (!_heap)
				__detail::fatal_error("parallel_executor::parallel_reduce", "allocation failed for reduction slots");
			_data = _heap.get();
		}

		~__slot_buffer() noexcept {
			if constexpr (stack_cap > 0) {
				if (_on_stack) {
					for (sizetype i = _count; i > 0; --i)
						_data[i - 1].~padded_slot<T>();
				}
			}
		}

		__slot_buffer(const __slot_buffer&) = delete;
		__slot_buffer& operator=(const __slot_buffer&) = delete;
		__slot_buffer(__slot_buffer&&) = delete;
		__slot_buffer& operator=(__slot_buffer&&) = delete;

		raze_nodiscard raze_always_inline padded_slot<T>* data() noexcept {
			return _data;
		}

		raze_nodiscard raze_always_inline padded_slot<T>& operator[](sizetype i) noexcept {
			return _data[i];
		}

	private:
		alignas(padded_slot<T>) std::byte _stack[storage_bytes];
		std::unique_ptr<padded_slot<T>[]> _heap;
		padded_slot<T>*                   _data     = nullptr;
		sizetype                          _count    = 0;
		bool                              _on_stack = false;
	};

	template <class Fn>
	struct __map_thunk {
		raze_never_inline static void call(void* raw, sizetype, sizetype offset, sizetype count) noexcept {
			__detail::invoke_guarded(
				"parallel_executor::parallel_map",
				*static_cast<Fn*>(raw),
				offset, count);
		}
	};

	template <class T, class ChunkFn, class CombineOp>
	struct __reduce_thunk {
		struct context {
			padded_slot<T>* slots;
			ChunkFn*        chunk_fn;
			CombineOp*      combine_op;
		};

		static constexpr bool chunk_nothrow =
			std::is_nothrow_invocable_v<ChunkFn&, sizetype, sizetype> &&
			std::is_nothrow_constructible_v<T, std::invoke_result_t<ChunkFn&, sizetype, sizetype>> &&
			std::is_nothrow_invocable_v<CombineOp&, T&&, T&&> &&
			std::is_nothrow_move_assignable_v<T>;

		static void call(void* raw, sizetype wid, sizetype offset, sizetype count) noexcept {
			auto& c = *static_cast<context*>(raw);
			auto body = [&]() noexcept(chunk_nothrow) {
				T partial = std::invoke(*c.chunk_fn, offset, count);
				auto& slot = c.slots[wid];
				if (slot.has_value())
					slot.value() = std::invoke(*c.combine_op, std::move(slot.value()), std::move(partial));
				else
					slot.emplace(std::move(partial));
			};
			__detail::invoke_guarded("parallel_executor::parallel_reduce", body);
		}
	};

	raze_nodiscard raze_always_inline static thread_pool& resolve_pool(thread_pool* p) noexcept {
		return p ? *p : thread_pool::default_pool();
	}

	raze_nodiscard raze_always_inline static sizetype effective_threads(
		const thread_pool& pool,
		sizetype requested_threads
	) noexcept {
		return (requested_threads > 0)
			? (std::min)(requested_threads, pool.thread_count())
			: pool.thread_count();
	}

	raze_nodiscard raze_always_inline static sizetype effective_grain(
		sizetype requested_grain,
		sizetype default_grain = 2048
	) noexcept {
		return (requested_grain > 0) ? requested_grain : default_grain;
	}

	raze_never_inline static __parallel_plan __prepare_parallel(
		thread_pool* custom_pool,
		sizetype total_size,
		sizetype requested_threads,
		sizetype grain,
		sizetype elem_size,
		sizetype align_bytes
	) noexcept {
		thread_pool& pool     = resolve_pool(custom_pool);
		const sizetype nthr   = effective_threads(pool, requested_threads);
		const auto geom       = calculate_chunk_geometry(total_size, nthr, grain, elem_size, align_bytes);
		const sizetype wcount = (geom.num_chunks <= 1 || nthr <= 1)
			? sizetype{ 1 }
			: (std::min)(nthr, geom.num_chunks);
		return { &pool, geom, wcount };
	}

	raze_never_inline static void wait_latch(spin_latch& latch, thread_pool& pool) noexcept {
		__detail::spin_backoff backoff;
		while (!latch.try_wait()) {
			if (pool.try_execute_one()) {
				backoff.reset();
				continue;
			}
			backoff.wait_step();
		}
	}

	raze_never_inline static void __dispatch_chunks_erased(
		thread_pool& pool,
		sizetype total_size,
		const chunk_geometry& geom,
		sizetype worker_count,
		void* ctx,
		chunk_fn_t fn
	) noexcept {
		if (geom.num_chunks == 0 || total_size == 0)
			return;
		if (worker_count <= 1 || geom.num_chunks <= 1) {
			fn(ctx, sizetype{ 0 }, sizetype{ 0 }, total_size);
			return;
		}

		const sizetype remote_workers = worker_count - 1;
		__shared_range_state state(fn, ctx, total_size, geom.chunk_size, geom.num_chunks, remote_workers);

		constexpr sizetype batch_cap = 64;
		alignas(inline_task) std::byte raw_batch[batch_cap * sizeof(inline_task)];
		auto* batch = reinterpret_cast<inline_task*>(raw_batch);

		sizetype next_wid = 1;
		while (next_wid <= remote_workers) {
			const sizetype remaining = remote_workers - (next_wid - 1);
			const sizetype batch_n   = (std::min)(remaining, batch_cap);

			for (sizetype i = 0; i < batch_n; ++i) {
				const sizetype wid = next_wid + i;
				::new (static_cast<void*>(batch + i)) inline_task([&state, wid]() noexcept {
					state.run_worker(wid);
					state.latch.count_down();
				});
			}

			pool.submit_bulk(batch, batch_n);

			for (sizetype i = batch_n; i > 0; --i)
				batch[i - 1].~inline_task();

			next_wid += batch_n;
		}

		state.run_worker(sizetype{ 0 });
		wait_latch(state.latch, pool);
	}

	raze_never_inline static void __parallel_map_with_pool(
		thread_pool* custom_pool,
		void* ctx,
		chunk_fn_t fn,
		sizetype total_size,
		const parallel_desc* desc
	) noexcept {
		const auto plan = __prepare_parallel(
			custom_pool, total_size, desc->requested_threads,
			desc->grain, desc->elem_size, desc->align_bytes);
		if (plan.worker_count <= 1) {
			fn(ctx, sizetype{ 0 }, sizetype{ 0 }, total_size);
			return;
		}
		__dispatch_chunks_erased(*plan.pool, total_size, plan.geom, plan.worker_count, ctx, fn);
	}

	raze_never_inline static void __parallel_map_default(
		void* ctx,
		chunk_fn_t fn,
		sizetype total_size,
		const parallel_desc* desc
	) noexcept {
		__parallel_map_with_pool(nullptr, ctx, fn, total_size, desc);
	}

	raze_never_inline static bool __parallel_map_erased(
		thread_pool* custom_pool,
		sizetype total_size,
		sizetype requested_threads,
		sizetype grain,
		sizetype elem_size,
		sizetype align_bytes,
		void* ctx,
		chunk_fn_t fn
	) noexcept {
		const auto plan = __prepare_parallel(
			custom_pool, total_size, requested_threads, grain, elem_size, align_bytes);
		if (plan.worker_count <= 1)
			return false;

		__dispatch_chunks_erased(*plan.pool, total_size, plan.geom, plan.worker_count, ctx, fn);
		return true;
	}

	template <sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes, class ChunkFn>
	raze_always_inline static void parallel_map_run(
		thread_pool* custom_pool,
		sizetype total_size,
		ChunkFn&& chunk_fn
	) noexcept {
		if (total_size == 0)
			return;

		using fn_t = std::remove_reference_t<ChunkFn>;
		void* raw  = const_cast<void*>(static_cast<const void*>(std::addressof(chunk_fn)));

		if constexpr (ReqThreads == 1) {
			__map_thunk<fn_t>::call(raw, sizetype{ 0 }, sizetype{ 0 }, total_size);
		}
		else {
			const auto* desc = par::select_cfg<ReqThreads, ReqGrain, ElemSize, AlignBytes>();
			if (total_size <= desc->grain) {
				__map_thunk<fn_t>::call(raw, sizetype{ 0 }, sizetype{ 0 }, total_size);
				return;
			}
			if (custom_pool != nullptr)
				__parallel_map_with_pool(custom_pool, raw, &__map_thunk<fn_t>::call, total_size, desc);
			else
				__parallel_map_default(raw, &__map_thunk<fn_t>::call, total_size, desc);
		}
	}

	template <class ChunkFn>
	raze_always_inline static bool parallel_map(
		thread_pool* custom_pool,
		sizetype total_size,
		sizetype requested_threads,
		sizetype requested_grain,
		sizetype elem_size,
		sizetype align_bytes,
		ChunkFn&& chunk_fn
	) noexcept {
		if (total_size == 0)
			return true;

		const sizetype grain = effective_grain(requested_grain);
		if (total_size <= grain || requested_threads == 1)
			return false;

		using fn_t = std::remove_reference_t<ChunkFn>;
		return __parallel_map_erased(
			custom_pool, total_size, requested_threads, grain, elem_size, align_bytes,
			const_cast<void*>(static_cast<const void*>(std::addressof(chunk_fn))),
			&__map_thunk<fn_t>::call);
	}

	template <class T, class ChunkFn, class CombineOp>
	raze_never_inline static void __reduce_single(
		sizetype total_size,
		ChunkFn& chunk_fn,
		T& init,
		CombineOp& combine_op
	) noexcept {
		constexpr bool single_nothrow =
			std::is_nothrow_invocable_v<ChunkFn&, sizetype, sizetype> &&
			std::is_nothrow_constructible_v<T, std::invoke_result_t<ChunkFn&, sizetype, sizetype>> &&
			std::is_nothrow_invocable_v<CombineOp&, T&&, T&&> &&
			std::is_nothrow_move_assignable_v<T>;

		auto body = [&]() noexcept(single_nothrow) {
			T partial = std::invoke(chunk_fn, sizetype{ 0 }, total_size);
			init = std::invoke(combine_op, std::move(init), std::move(partial));
		};
		__detail::invoke_guarded("parallel_executor::parallel_reduce[single]", body);
	}

	template <class T, class ChunkFn, class CombineOp>
	raze_never_inline static void __parallel_reduce_execute(
		const __parallel_plan& plan,
		sizetype total_size,
		ChunkFn& chunk_fn,
		T& init,
		CombineOp& combine_op
	) noexcept {
		__slot_buffer<T> slots(plan.worker_count);

		using thunk_t = __reduce_thunk<T, ChunkFn, CombineOp>;
		typename thunk_t::context rctx{ slots.data(), std::addressof(chunk_fn), std::addressof(combine_op) };

		__dispatch_chunks_erased(
			*plan.pool, total_size, plan.geom, plan.worker_count,
			static_cast<void*>(std::addressof(rctx)),
			&thunk_t::call);

		constexpr bool fold_nothrow =
			std::is_nothrow_invocable_v<CombineOp&, T&&, T&&> &&
			std::is_nothrow_move_assignable_v<T>;

		auto fold_body = [&]() noexcept(fold_nothrow) {
			for (sizetype i = 0; i < plan.worker_count; ++i) {
				if (slots[i].has_value())
					init = std::invoke(combine_op, std::move(init), std::move(slots[i].value()));
			}
		};
		__detail::invoke_guarded("parallel_executor::parallel_reduce[fold]", fold_body);
	}

	template <class T, class ChunkFn, class CombineOp>
	raze_never_inline static void __parallel_reduce_with_pool(
		thread_pool* custom_pool,
		sizetype total_size,
		const parallel_desc* desc,
		ChunkFn& chunk_fn,
		T& init,
		CombineOp& combine_op
	) noexcept {
		if (total_size <= desc->grain || desc->requested_threads == 1) {
			__reduce_single<T>(total_size, chunk_fn, init, combine_op);
			return;
		}
		const auto plan = __prepare_parallel(
			custom_pool, total_size, desc->requested_threads,
			desc->grain, desc->elem_size, desc->align_bytes);
		if (plan.worker_count <= 1) {
			__reduce_single<T>(total_size, chunk_fn, init, combine_op);
			return;
		}
		__parallel_reduce_execute<T>(plan, total_size, chunk_fn, init, combine_op);
	}

	template <class T, class ChunkFn, class CombineOp>
	raze_never_inline static void __parallel_reduce_default(
		sizetype total_size,
		const parallel_desc* desc,
		ChunkFn& chunk_fn,
		T& init,
		CombineOp& combine_op
	) noexcept {
		__parallel_reduce_with_pool<T>(nullptr, total_size, desc, chunk_fn, init, combine_op);
	}

	template <class T, sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes, class ChunkFn, class CombineOp>
	raze_always_inline static void parallel_reduce_run(
		thread_pool* custom_pool,
		sizetype total_size,
		ChunkFn&& chunk_fn,
		T& init,
		CombineOp&& combine_op
	) noexcept {
		if (total_size == 0)
			return;

		if constexpr (ReqThreads == 1) {
			__reduce_single<T>(total_size, chunk_fn, init, combine_op);
		}
		else {
			const auto* desc = par::select_cfg<ReqThreads, ReqGrain, ElemSize, AlignBytes>();
			if (custom_pool != nullptr)
				__parallel_reduce_with_pool<T>(custom_pool, total_size, desc, chunk_fn, init, combine_op);
			else
				__parallel_reduce_default<T>(total_size, desc, chunk_fn, init, combine_op);
		}
	}

	template <class T, sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes, class ChunkFn, class CombineOp>
	raze_always_inline static bool parallel_reduce_if_large(
		thread_pool* custom_pool,
		sizetype total_size,
		ChunkFn&& chunk_fn,
		T& init,
		CombineOp&& combine_op
	) noexcept {
		if (total_size == 0)
			return true;

		if constexpr (ReqThreads == 1) {
			return false;
		}
		else {
			const auto* desc = par::select_cfg<ReqThreads, ReqGrain, ElemSize, AlignBytes>();
			if (total_size <= desc->grain)
				return false;
			if (custom_pool != nullptr)
				__parallel_reduce_with_pool<T>(custom_pool, total_size, desc, chunk_fn, init, combine_op);
			else
				__parallel_reduce_default<T>(total_size, desc, chunk_fn, init, combine_op);
			return true;
		}
	}

	template <class T, class ChunkFn, class CombineOp>
	raze_always_inline static bool parallel_reduce(
		thread_pool* custom_pool,
		sizetype total_size,
		sizetype requested_threads,
		sizetype requested_grain,
		sizetype elem_size,
		sizetype align_bytes,
		ChunkFn&& chunk_fn,
		T& init,
		CombineOp&& combine_op
	) noexcept {
		if (total_size == 0)
			return true;

		const sizetype grain = effective_grain(requested_grain);
		if (total_size <= grain || requested_threads == 1)
			return false;

		const auto plan = __prepare_parallel(
			custom_pool, total_size, requested_threads, grain, elem_size, align_bytes);
		if (plan.worker_count <= 1)
			return false;

		__parallel_reduce_execute<T>(plan, total_size, chunk_fn, init, combine_op);
		return true;
	}
};

__RAZE_CONCURRENCY_NAMESPACE_END

extern "C" raze_never_inline inline void raze_par_map_pool(
	void*                                   custom_pool,
	void*                                   ctx,
	raze::concurrency::map_fn_t             fn,
	raze::sizetype                          total_size,
	const raze::concurrency::parallel_desc* desc
) noexcept {
	if (total_size <= desc->grain || desc->requested_threads == 1) {
		fn(ctx, raze::sizetype{ 0 }, total_size);
		return;
	}
	auto* pool = static_cast<raze::concurrency::thread_pool*>(custom_pool);
	const auto plan = raze::concurrency::parallel_executor::__prepare_parallel(
		pool, total_size, desc->requested_threads,
		desc->grain, desc->elem_size, desc->align_bytes);
	if (plan.worker_count <= 1) {
		fn(ctx, raze::sizetype{ 0 }, total_size);
		return;
	}
	struct map_adapter {
		void*                       ctx;
		raze::concurrency::map_fn_t fn;
	} ad{ ctx, fn };
	raze::concurrency::parallel_executor::__dispatch_chunks_erased(
		*plan.pool, total_size, plan.geom, plan.worker_count,
		static_cast<void*>(&ad),
		+[](void* raw, raze::sizetype, raze::sizetype off, raze::sizetype cnt) noexcept {
			auto* a = static_cast<map_adapter*>(raw);
			a->fn(a->ctx, off, cnt);
		});
}

extern "C" raze_never_inline inline void raze_par_map(
	void*                                   ctx,
	raze::concurrency::map_fn_t             fn,
	raze::sizetype                          total_size,
	const raze::concurrency::parallel_desc* desc
) noexcept {
	if (total_size <= desc->grain || desc->requested_threads == 1) {
		fn(ctx, raze::sizetype{ 0 }, total_size);
		return;
	}
	raze_par_map_pool(nullptr, ctx, fn, total_size, desc);
}

namespace raze::par {

template <sizetype ReqThreads, sizetype ReqGrain, sizetype ElemSize, sizetype AlignBytes>
raze_always_inline void run_map(
	concurrency::thread_pool* custom_pool,
	sizetype total_size,
	void* ctx,
	concurrency::map_fn_t fn
) noexcept {
	if constexpr (ReqThreads == 1) {
		fn(ctx, sizetype{ 0 }, total_size);
	}
	else {
		const auto* desc = select_cfg<ReqThreads, ReqGrain, ElemSize, AlignBytes>();
		if (custom_pool != nullptr)
			::raze_par_map_pool(custom_pool, ctx, fn, total_size, desc);
		else
			::raze_par_map(ctx, fn, total_size, desc);
	}
}

} // namespace raze::par
