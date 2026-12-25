#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_UNROLLER_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_UNROLLER_H_
#include <src/raze/options/Traits.h>
#include <src/raze/vx/hw/x86/memory/ConditionalMemAccessNative.h>
#include <src/raze/options/As.h>
#include <src/raze/vx/hw/configurable/mask/FirstN.h>
#include <src/raze/meta/tuple/storage/Pack.h>
#include <src/raze/algorithm/TailMask.h>
#include <bit>
#include <utility>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <sizetype N, class Fn>
raze_always_inline constexpr void unroll_seq(Fn&& fn) {
	[&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
		(fn(std::integral_constant<sizetype, Is>{}), ...);
	}(std::make_index_sequence<N>{});
}

template <sizetype N, class Fn>
raze_always_inline constexpr bool unroll_seq_while(Fn&& fn) {
	return [&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda -> bool {
		return (fn(std::integral_constant<sizetype, Is>{}) && ...);
	}(std::make_index_sequence<N>{});
}

template <sizetype Offset, sizetype SubN, class LoadFn, class StoreFn>
raze_always_inline void unroll_batch_slice1(LoadFn& load_fn, StoreFn& store_fn) noexcept {
	[&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
		[&](auto&&... loaded) raze_always_inline_lambda {
			(store_fn(std::integral_constant<sizetype, Offset + Is>{}, meta::nth_arg<Is>(loaded...)), ...);
		}(load_fn(std::integral_constant<sizetype, Offset + Is>{})...);
	}(std::make_index_sequence<SubN>{});
}

template <sizetype N, sizetype MaxBatch = 2, class LoadFn, class StoreFn>
raze_always_inline void unroll_batched(LoadFn&& load_fn, StoreFn&& store_fn) noexcept {
	if constexpr (N <= MaxBatch) {
		if constexpr (N > 0)
			unroll_batch_slice1<0, N>(load_fn, store_fn);
	}
	else {
		constexpr sizetype full_batches = N / MaxBatch;
		constexpr sizetype rem = N % MaxBatch;

		unroll_seq<full_batches>([&](auto batch) raze_always_inline_lambda {
			unroll_batch_slice1<batch * MaxBatch, MaxBatch>(load_fn, store_fn);
		});

		if constexpr (rem != 0)
			unroll_batch_slice1<full_batches * MaxBatch, rem>(load_fn, store_fn);
	}
}

template <sizetype Offset, sizetype SubN, class LoadA, class LoadB, class StoreA, class StoreB>
raze_always_inline void unroll_batch_slice(
	LoadA& load_a, LoadB& load_b, StoreA& store_a, StoreB& store_b) noexcept
{
	[&] <sizetype... Is> (std::index_sequence<Is...>) raze_always_inline_lambda {
		[&](auto&&... loaded) raze_always_inline_lambda {
			(store_a(std::integral_constant<sizetype, Offset + Is>{}, meta::nth_arg<SubN + Is>(loaded...)), ...);
			(store_b(std::integral_constant<sizetype, Offset + Is>{}, meta::nth_arg<Is>(loaded...)), ...);
		}(load_a(std::integral_constant<sizetype, Offset + Is>{})...,
		  load_b(std::integral_constant<sizetype, Offset + Is>{})...);
	}(std::make_index_sequence<SubN>{});
}

template <sizetype N, sizetype MaxBatch = 2, class LoadA, class LoadB, class StoreA, class StoreB>
raze_always_inline void unroll_batched(
	LoadA&& load_a, LoadB&& load_b, StoreA&& store_a, StoreB&& store_b) noexcept
{
	if constexpr (N <= MaxBatch) {
		if constexpr (N > 0)
			unroll_batch_slice<0, N>(load_a, load_b, store_a, store_b);
	}
	else {
		constexpr sizetype full_batches = N / MaxBatch;
		constexpr sizetype rem = N % MaxBatch;

		unroll_seq<full_batches>([&](auto batch) raze_always_inline_lambda {
			unroll_batch_slice<batch * MaxBatch, MaxBatch>(load_a, load_b, store_a, store_b);
		});

		if constexpr (rem != 0)
			unroll_batch_slice<full_batches * MaxBatch, rem>(load_a, load_b, store_a, store_b);
	}
}

template <sizetype Bound, class ChunkFn>
raze_always_inline constexpr auto unroll_tail(sizetype& count, ChunkFn& chunk_fn) {
	constexpr bool has_early_exit = std::same_as<decltype(chunk_fn(std::integral_constant<sizetype, 1>{})), bool>;
	if constexpr (Bound > 1) {
		if constexpr (std::has_single_bit(Bound)) {
			constexpr sizetype step = Bound / 2;
			if constexpr (step >= 2) {
				if (count >= step) {
					if constexpr (has_early_exit) {
						if (!chunk_fn(std::integral_constant<sizetype, step>{})) return false;
					}
					else {
						chunk_fn(std::integral_constant<sizetype, step>{});
					}
					count -= step;
				}
				return unroll_tail<step>(count, chunk_fn);
			}
			else {
				if (count != 0) {
					if constexpr (has_early_exit) {
						if (!chunk_fn(std::integral_constant<sizetype, 1>{})) return false;
					}
					else {
						chunk_fn(std::integral_constant<sizetype, 1>{});
					}
				}
				if constexpr (has_early_exit) return true;
			}
		}
		else {
			raze_disable_unrolling
			while (count != 0) {
				if constexpr (has_early_exit) {
					if (!chunk_fn(std::integral_constant<sizetype, 1>{})) return false;
				}
				else {
					chunk_fn(std::integral_constant<sizetype, 1>{});
				}
				--count;
			}
			if constexpr (has_early_exit) return true;
		}
	}
	else {
		if constexpr (has_early_exit) return true;
	}
}

template <sizetype Unroll, class ChunkFn>
raze_always_inline constexpr auto unroll_loop(sizetype count, ChunkFn&& chunk_fn) {
	constexpr bool has_early_exit = std::same_as<decltype(chunk_fn(std::integral_constant<sizetype, 1>{})), bool>;
	if constexpr (Unroll <= 1) {
		raze_disable_unrolling
		while (count != 0) {
			if constexpr (has_early_exit) {
				if (!chunk_fn(std::integral_constant<sizetype, 1>{})) return false;
			}
			else {
				chunk_fn(std::integral_constant<sizetype, 1>{});
			}
			--count;
		}
		if constexpr (has_early_exit) return true;
	}
	else {
		raze_disable_unrolling
		while (count >= Unroll) {
			if constexpr (has_early_exit) {
				if (!chunk_fn(std::integral_constant<sizetype, Unroll>{})) return false;
			}
			else {
				chunk_fn(std::integral_constant<sizetype, Unroll>{});
			}
			count -= Unroll;
		}
		return unroll_tail<Unroll>(count, chunk_fn);
	}
}

template <class Traits>
struct unroller_t {
	template <class ChunkFn>
	static raze_always_inline constexpr decltype(auto) loop(sizetype count, ChunkFn&& chunk_fn) {
		return unroll_loop<get_unrolling<Traits>()>(count, std::forward<ChunkFn>(chunk_fn));
	}

	template <class StepFn>
	static raze_always_inline constexpr void unroll_each(sizetype count, StepFn&& step_fn) {
		loop(count, [&step_fn] <sizetype N> (std::integral_constant<sizetype, N>) raze_always_inline_lambda {
			unroll_seq<N>(step_fn);
		});
	}
	template <class Fn>
	static raze_always_inline constexpr decltype(auto) get_result(Fn& f) {
#if defined(RAZE_TARGET_NAMESPACE)
		if constexpr (requires { f.mt_result(); }) return f.mt_result();
		else
#endif
		return f.result();
	}

	template <class Tag>
	struct impl {
		constexpr impl() noexcept = default;
		constexpr ~impl() noexcept = default;

		struct mask_generator {
			typename Tag::mask_type m;

			raze_always_inline explicit mask_generator(i32 n) noexcept
				: m(vx::first_n(n, as<typename Tag::mask_type>()))
			{}

			raze_always_inline typename Tag::mask_type operator()() const noexcept {
				return m;
			}
		};

		static raze_always_inline mask_generator make_mask_generator(i32 n) noexcept {
			return mask_generator(n);
		}

		template <class F>
		static consteval bool can_process_tail() noexcept {
			return requires(F& fn, sizetype n) {
				fn(Tag{ uninitialized }, algorithm::tail_mask(n, std::declval<mask_generator>()));
			};
		}

		template <class F>
		constexpr raze_always_inline auto operator()(sizetype aligned_size, sizetype tail_size, F& f) const
			requires(!std::same_as<Tag, vx::scalar_tag>)
		{
			if constexpr (requires { f(Tag{ uninitialized }, aligned_size); }) {
				constexpr auto has_early_exit = std::same_as<decltype(f(Tag{ uninitialized }, aligned_size)), bool>;

#if defined(raze_cpp_msvc_only) || (defined(raze_cpp_gnu_only) && !defined(RAZE_GCC_SRA_LARGE_LIMIT))
				// Ignore unrolling
				if constexpr (has_early_exit) {
					if (!f(Tag{ uninitialized }, aligned_size)) {
						if constexpr (requires { f.result(); }) return get_result(f);
						else return;
					}
				}
				else {
					f(Tag{ uninitialized }, aligned_size);
				}
#else
				constexpr auto unrolling = get_unrolling<Traits>();
				using UnrolledTag = vx::simd<typename Tag::value_type, vx::resize_abi_t<vx::abi_t<Tag>, Tag::size() * unrolling>>;

				if constexpr (unrolling > 1 && requires { f(UnrolledTag{ uninitialized }, aligned_size); }) {
					auto unrolled_size = aligned_size - (aligned_size % (sizeof(Tag) * unrolling));

					if (unrolled_size != 0) {
						if constexpr (has_early_exit) {
							if (!f(UnrolledTag{ uninitialized }, unrolled_size))
							{
								if constexpr (requires { f.result(); }) return get_result(f);
								else return;
							}
						}
						else {
							f(UnrolledTag{ uninitialized }, unrolled_size);
						}
					}

					aligned_size -= unrolled_size;

					if (aligned_size >= sizeof(Tag)) {
						if constexpr (has_early_exit) {
							if (!f(Tag{ uninitialized }, aligned_size)) {
								if constexpr (requires { f.result(); }) return get_result(f);
								else return;
							}
						}
						else {
							f(Tag{ uninitialized }, aligned_size);
						}
					}
				}
				else {
					if constexpr (has_early_exit) {
						if (!f(Tag{ uninitialized }, aligned_size)) {
							if constexpr (requires { f.result(); }) return get_result(f);
							else return;
						}
					}
					else {
						f(Tag{ uninitialized }, aligned_size);
					}
				}
#endif // defined(raze_cpp_msvc_only) || (defined(raze_cpp_gnu_only) && !defined(RAZE_GCC_SRA_LARGE_LIMIT))

				constexpr auto shift = std::countr_zero(sizeof(typename Tag::value_type));

				if constexpr (vx::native_conditional_memory_access<vx::abi_t<Tag>::isa, typename Tag::value_type> && can_process_tail<F>()) {
					if (tail_size != 0)
						f(Tag{ uninitialized }, algorithm::tail_mask(tail_size, make_mask_generator(static_cast<i32>(tail_size >> shift))));
				}
				else {
					f();
				}
			}
			else {
				f();
			}

			if constexpr (requires { f.result(); }) return get_result(f);
		}

		template <class F>
		constexpr raze_always_inline auto operator()(sizetype tail_size, F& f) const
			requires(!std::same_as<Tag, vx::scalar_tag>)
		{
			constexpr auto shift = std::countr_zero(sizeof(typename Tag::value_type));

			if constexpr (vx::native_conditional_memory_access<vx::abi_t<Tag>::isa, typename Tag::value_type> && can_process_tail<F>()) {
				if (tail_size != 0)
					f(Tag{ uninitialized }, algorithm::tail_mask(tail_size, make_mask_generator(static_cast<i32>(tail_size >> shift))));
			}
			else {
				f();
			}

			if constexpr (requires { f.result(); }) return get_result(f);
		}

		template <class F>
		constexpr raze_always_inline auto operator()(F& f) const
			requires(std::same_as<Tag, vx::scalar_tag>)
		{
			f();
			if constexpr (requires { f.result(); }) return get_result(f);
		}
	};
};

template <class Traits, class V>
static inline constexpr auto unroller = typename unroller_t<Traits>::template impl<V>{};

__RAZE_OPTIONS_NAMESPACE_END
#endif
