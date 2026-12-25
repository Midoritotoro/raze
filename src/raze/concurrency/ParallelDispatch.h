#if !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_SRC_RAZE_CONCURRENCY_PARALLELDISPATCH_H_)
#define RAZE_GUARD_SRC_RAZE_CONCURRENCY_PARALLELDISPATCH_H_ 1

#include <src/raze/concurrency/ParallelFwd.h>
#include <src/raze/concurrency/ParallelExecutor.h>
#include <src/raze/options/Traits.h>

#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>

namespace raze::meta {
struct target_identity;
}

namespace raze::par {

template <class P>
inline constexpr bool is_identity_proj_v =
	std::is_same_v<std::remove_cvref_t<P>, std::identity> ||
	std::is_same_v<std::remove_cvref_t<P>, meta::target_identity>;

using default_tr_t = options::traits_t<
	options::settings<std::remove_cvref_t<decltype(options::unroll<4>)>>>;

template <sizetype I, class T>
struct ctx_slot {
	raze_no_unique_address T value;

	template <class U>
	raze_always_inline explicit ctx_slot(U&& u)
		noexcept(std::is_nothrow_constructible_v<T, U&&>)
		: value(std::forward<U>(u))
	{}
};

template <class IndexSeq, class... Ts>
struct ctx_impl;

template <sizetype... Is, class... Ts>
struct ctx_impl<std::index_sequence<Is...>, Ts...> : ctx_slot<Is, Ts>... {
	template <class... Us>
	raze_always_inline explicit ctx_impl(Us&&... us)
		noexcept((std::is_nothrow_constructible_v<Ts, Us&&> && ...))
		: ctx_slot<Is, Ts>(std::forward<Us>(us))...
	{}

	template <sizetype I>
	raze_always_inline auto& get() noexcept {
		using Elem = std::tuple_element_t<I, std::tuple<Ts...>>;
		return static_cast<ctx_slot<I, Elem>&>(*this).value;
	}

	template <sizetype Offset, class Fn>
	raze_always_inline decltype(auto) with_tail(Fn&& fn) {
		return [&]<sizetype... Js>(std::index_sequence<Js...>) raze_always_inline_lambda -> decltype(auto) {
			return fn(this->template get<Offset + Js>()...);
		}(std::make_index_sequence<sizeof...(Ts) - Offset>{});
	}
};

template <class... Ts>
using ctx = ctx_impl<std::index_sequence_for<Ts...>, Ts...>;

template <class It1, class It2>
raze_nodiscard raze_always_inline bool disjoint_or_same(It1 first, It2 out, sizetype n) noexcept {
	if constexpr (std::contiguous_iterator<It1> && std::contiguous_iterator<It2>) {
		const auto ov = concurrency::classify_memory_overlap(
			std::to_address(first), std::to_address(out), n);
		return ov == concurrency::memory_overlap::disjoint ||
			ov == concurrency::memory_overlap::same_element_wise;
	}
	else {
		return false;
	}
}

template <template <class> class Algo, sizetype A0, sizetype S0, class ChunkTraits, class... Args>
raze_always_inline decltype(auto) invoke_chunk1(const ChunkTraits& chunk_tr, sizetype off, Args&&... args) {
	if constexpr (A0 > 1) {
		if ((off * S0) % A0 == 0)
			return options::rebind_algo<Algo>(chunk_tr)(std::forward<Args>(args)...);
		return options::rebind_algo<Algo>(options::drop_alignment(chunk_tr))(std::forward<Args>(args)...);
	}
	else {
		return options::rebind_algo<Algo>(chunk_tr)(std::forward<Args>(args)...);
	}
}

template <template <class> class Algo, sizetype A0, sizetype A1, sizetype S0, sizetype S1,
	class ChunkTraits, class... Args>
raze_always_inline decltype(auto) invoke_chunk2(const ChunkTraits& chunk_tr, sizetype off, Args&&... args) {
	if constexpr (A0 > 1 || A1 > 1) {
		const bool ok0 = (A0 <= 1) || ((off * S0) % A0 == 0);
		const bool ok1 = (A1 <= 1) || ((off * S1) % A1 == 0);
		if (ok0 && ok1)
			return options::rebind_algo<Algo>(chunk_tr)(std::forward<Args>(args)...);
		return options::rebind_algo<Algo>(options::drop_alignment(chunk_tr))(std::forward<Args>(args)...);
	}
	else {
		return options::rebind_algo<Algo>(chunk_tr)(std::forward<Args>(args)...);
	}
}

// ---------------------------------------------------------------------------
// Unified map thunks (1/2/3 ranges, default or custom ChunkTraits)
// ---------------------------------------------------------------------------
template <template <class> class Algo, class ChunkTraits, class It, sizetype ReqAlign, sizetype ElemSz, class... Args>
raze_never_inline void map1_thunk(void* raw, sizetype, sizetype off, sizetype cnt) noexcept {
	static_assert(std::is_default_constructible_v<ChunkTraits>);
	auto* c = static_cast<ctx<It, Args...>*>(raw);
	using diff_t = std::iter_difference_t<It>;
	const auto b = c->template get<0>() + static_cast<diff_t>(off);
	const auto e = b + static_cast<diff_t>(cnt);
	__RAZE_PAR_TRY {
		c->template with_tail<1>([&](auto&... tail) raze_always_inline_lambda {
			if constexpr (ReqAlign > 1) {
				if ((off * ElemSz) % ReqAlign == 0)
					options::rebind_algo<Algo>(ChunkTraits{})(b, e, tail...);
				else
					options::rebind_algo<Algo>(options::drop_alignment(ChunkTraits{}))(b, e, tail...);
			}
			else {
				options::rebind_algo<Algo>(ChunkTraits{})(b, e, tail...);
			}
		});
	}
	__RAZE_PAR_CATCH("raze::par::map1")
}

template <template <class> class Algo, class ChunkTraits, class InIt, class OutIt, sizetype A0, sizetype A1, class... Args>
raze_never_inline void map2_thunk(void* raw, sizetype, sizetype off, sizetype cnt) noexcept {
	static_assert(std::is_default_constructible_v<ChunkTraits>);
	auto* c = static_cast<ctx<InIt, OutIt, Args...>*>(raw);
	using in_diff_t  = std::iter_difference_t<InIt>;
	using out_diff_t = std::iter_difference_t<OutIt>;
	constexpr sizetype in_sz  = sizeof(std::iter_value_t<InIt>);
	constexpr sizetype out_sz = sizeof(std::iter_value_t<OutIt>);
	const auto b = c->template get<0>() + static_cast<in_diff_t>(off);
	const auto e = b + static_cast<in_diff_t>(cnt);
	const auto o = c->template get<1>() + static_cast<out_diff_t>(off);
	__RAZE_PAR_TRY {
		c->template with_tail<2>([&](auto&... tail) raze_always_inline_lambda {
			if constexpr (A0 > 1 || A1 > 1) {
				const bool ok0 = (A0 <= 1) || ((off * in_sz) % A0 == 0);
				const bool ok1 = (A1 <= 1) || ((off * out_sz) % A1 == 0);
				if (ok0 && ok1)
					options::rebind_algo<Algo>(ChunkTraits{})(b, e, o, tail...);
				else
					options::rebind_algo<Algo>(options::drop_alignment(ChunkTraits{}))(b, e, o, tail...);
			}
			else {
				options::rebind_algo<Algo>(ChunkTraits{})(b, e, o, tail...);
			}
		});
	}
	__RAZE_PAR_CATCH("raze::par::map2")
}

template <template <class> class Algo, class ChunkTraits, class InIt1, class InIt2, class OutIt,
	sizetype A0, sizetype A1, sizetype A2, class... Args>
raze_never_inline void map3_thunk(void* raw, sizetype, sizetype off, sizetype cnt) noexcept {
	static_assert(std::is_default_constructible_v<ChunkTraits>);
	auto* c = static_cast<ctx<InIt1, InIt2, OutIt, Args...>*>(raw);
	using d1_t = std::iter_difference_t<InIt1>;
	using d2_t = std::iter_difference_t<InIt2>;
	using do_t = std::iter_difference_t<OutIt>;
	constexpr sizetype s0 = sizeof(std::iter_value_t<InIt1>);
	constexpr sizetype s1 = sizeof(std::iter_value_t<InIt2>);
	constexpr sizetype s2 = sizeof(std::iter_value_t<OutIt>);
	const auto b1 = c->template get<0>() + static_cast<d1_t>(off);
	const auto e1 = b1 + static_cast<d1_t>(cnt);
	const auto b2 = c->template get<1>() + static_cast<d2_t>(off);
	const auto e2 = b2 + static_cast<d2_t>(cnt);
	const auto o  = c->template get<2>() + static_cast<do_t>(off);
	__RAZE_PAR_TRY {
		c->template with_tail<3>([&](auto&... tail) raze_always_inline_lambda {
			if constexpr (A0 > 1 || A1 > 1 || A2 > 1) {
				const bool ok0 = (A0 <= 1) || ((off * s0) % A0 == 0);
				const bool ok1 = (A1 <= 1) || ((off * s1) % A1 == 0);
				const bool ok2 = (A2 <= 1) || ((off * s2) % A2 == 0);
				if (ok0 && ok1 && ok2)
					options::rebind_algo<Algo>(ChunkTraits{})(b1, e1, b2, e2, o, tail...);
				else
					options::rebind_algo<Algo>(options::drop_alignment(ChunkTraits{}))(b1, e1, b2, e2, o, tail...);
			}
			else {
				options::rebind_algo<Algo>(ChunkTraits{})(b1, e1, b2, e2, o, tail...);
			}
		});
	}
	__RAZE_PAR_CATCH("raze::par::map3")
}

// ---------------------------------------------------------------------------
// Unified 1-range reduce chunk wrapper
// ---------------------------------------------------------------------------
template <template <class> class Algo, class ChunkTraits, class It, sizetype ReqAlign, class... Args>
struct reduce1_chunk : ctx<It, Args...> {
	static_assert(std::is_default_constructible_v<ChunkTraits>);
	using base_t = ctx<It, Args...>;
	using base_t::base_t;

	std::iter_difference_t<It> operator()(sizetype off, sizetype cnt) {
		using diff_t = std::iter_difference_t<It>;
		const auto b = this->template get<0>() + static_cast<diff_t>(off);
		const auto e = b + static_cast<diff_t>(cnt);
		return this->template with_tail<1>([&](auto&... tail) {
			if constexpr (ReqAlign > 1) {
				if ((off * sizeof(std::iter_value_t<It>)) % ReqAlign == 0)
					return options::rebind_algo<Algo>(ChunkTraits{})(b, e, tail...);
				return options::rebind_algo<Algo>(options::drop_alignment(ChunkTraits{}))(b, e, tail...);
			}
			else {
				return options::rebind_algo<Algo>(ChunkTraits{})(b, e, tail...);
			}
		});
	}
};

// ---------------------------------------------------------------------------
// High-level algorithm entry helpers
// ---------------------------------------------------------------------------
template <sizetype ElemSize, sizetype AlignBytes, class TraitsObj>
raze_always_inline void dispatch_map(
	const TraitsObj& tr,
	sizetype total_size,
	void* raw_ctx,
	concurrency::chunk_fn_t fn
) noexcept {
	constexpr bool has_pool = std::remove_cvref_t<TraitsObj>::contains(options::pool_key);
	if constexpr (options::has_static_threads<TraitsObj>() && options::has_static_grain_size<TraitsObj>()) {
		run_map<options::get_threads<TraitsObj>(), options::get_grain_size<TraitsObj>(), ElemSize, AlignBytes, has_pool>(
			options::get_pool(tr), total_size, raw_ctx, fn);
	}
	else if constexpr (options::is_static_single_thread<TraitsObj>()) {
		fn(raw_ctx, sizetype{ 0 }, sizetype{ 0 }, total_size);
	}
	else {
		const auto desc = concurrency::parallel_desc::make(
			options::get_threads(tr), options::get_grain_size(tr), ElemSize, AlignBytes);
		if constexpr (has_pool)
			::raze_par_map_pool(options::get_pool(tr), raw_ctx, fn, total_size, &desc);
		else
			::raze_par_map(raw_ctx, fn, total_size, &desc);
	}
}

template <class T, sizetype ElemSize, sizetype AlignBytes, class TraitsObj, class ChunkFn, class CombineOp>
raze_always_inline void dispatch_reduce_run(
	const TraitsObj& tr,
	sizetype total_size,
	ChunkFn&& chunk_fn,
	T& init,
	CombineOp&& combine_op
) noexcept {
	constexpr bool has_pool = std::remove_cvref_t<TraitsObj>::contains(options::pool_key);
	if constexpr (options::has_static_threads<TraitsObj>() && options::has_static_grain_size<TraitsObj>()) {
		concurrency::parallel_executor::parallel_reduce_run<
			T, options::get_threads<TraitsObj>(), options::get_grain_size<TraitsObj>(), ElemSize, AlignBytes, has_pool>(
			options::get_pool(tr), total_size, chunk_fn, init, combine_op);
	}
	else {
		if (total_size == 0)
			return;

		if constexpr (options::is_static_single_thread<TraitsObj>()) {
			concurrency::parallel_executor::__reduce_single<T>(total_size, chunk_fn, init, combine_op);
		}
		else {
			const auto desc = concurrency::parallel_desc::make(
				options::get_threads(tr), options::get_grain_size(tr), ElemSize, AlignBytes);
			concurrency::parallel_executor::__dispatch_reduce_desc<T, has_pool>(
				options::get_pool(tr), total_size, &desc, chunk_fn, init, combine_op);
		}
	}
}

template <template <class> class Algo, sizetype ElemSz, class TraitsObj, class It, class... Args>
raze_always_inline void map1(const TraitsObj& tr, It first, sizetype n, Args&&... args) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype req_align = options::alignment_of<TraitsObj, 0, 1>();
	constexpr bool is_def = options::is_default_par_traits<chunk_tr_t>();
	using active_tr_t = std::conditional_t<is_def, default_tr_t, chunk_tr_t>;

	ctx<It, std::decay_t<Args>...> c(first, std::forward<Args>(args)...);
	dispatch_map<ElemSz, req_align>(
		tr, n, static_cast<void*>(&c),
		&map1_thunk<Algo, active_tr_t, It, (is_def ? 1 : req_align), ElemSz, std::decay_t<Args>...>);
}

template <template <class> class Algo, class TraitsObj, class It, class Proj, class... Args>
raze_always_inline void map1_proj(const TraitsObj& tr, It first, sizetype n, Proj&& proj, Args&&... args) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype req_align = options::alignment_of<TraitsObj, 0, 1>();
	constexpr sizetype elem_sz   = sizeof(std::iter_value_t<It>);

	if constexpr (options::is_default_par_traits<chunk_tr_t>() && is_identity_proj_v<Proj>) {
		ctx<It, std::decay_t<Args>...> c(first, std::forward<Args>(args)...);
		dispatch_map<elem_sz, req_align>(
			tr, n, static_cast<void*>(&c),
			&map1_thunk<Algo, default_tr_t, It, 1, elem_sz, std::decay_t<Args>...>);
	}
	else {
		ctx<It, std::decay_t<Args>..., std::decay_t<Proj>> c(
			first, std::forward<Args>(args)..., std::forward<Proj>(proj));
		dispatch_map<elem_sz, req_align>(
			tr, n, static_cast<void*>(&c),
			&map1_thunk<Algo, chunk_tr_t, It, req_align, elem_sz, std::decay_t<Args>..., std::decay_t<Proj>>);
	}
}

template <template <class> class Algo, class TraitsObj, class InIt, class OutIt>
raze_always_inline void map2(const TraitsObj& tr, InIt first, OutIt out, sizetype n) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype a0        = options::alignment_of<TraitsObj, 0, 2>();
	constexpr sizetype a1        = options::alignment_of<TraitsObj, 1, 2>();
	constexpr sizetype max_align = (a0 > a1) ? a0 : a1;
	constexpr sizetype in_sz     = sizeof(std::iter_value_t<InIt>);
	constexpr sizetype out_sz    = sizeof(std::iter_value_t<OutIt>);
	constexpr sizetype min_sz    = (in_sz < out_sz) ? in_sz : out_sz;
	constexpr bool is_def        = options::is_default_par_traits<chunk_tr_t>();
	using active_tr_t            = std::conditional_t<is_def, default_tr_t, chunk_tr_t>;

	ctx<InIt, OutIt> c(first, std::move(out));
	dispatch_map<min_sz, max_align>(
		tr, n, static_cast<void*>(&c),
		&map2_thunk<Algo, active_tr_t, InIt, OutIt, (is_def ? 1 : a0), (is_def ? 1 : a1)>);
}

template <template <class> class Algo, class TraitsObj, class InIt, class OutIt, class Proj, class F>
raze_always_inline void map2_proj(const TraitsObj& tr, InIt first, OutIt out, sizetype n, Proj&& proj, F&& f) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype a0        = options::alignment_of<TraitsObj, 0, 2>();
	constexpr sizetype a1        = options::alignment_of<TraitsObj, 1, 2>();
	constexpr sizetype max_align = (a0 > a1) ? a0 : a1;
	constexpr sizetype in_sz     = sizeof(std::iter_value_t<InIt>);
	constexpr sizetype out_sz    = sizeof(std::iter_value_t<OutIt>);
	constexpr sizetype min_sz    = (in_sz < out_sz) ? in_sz : out_sz;

	if constexpr (options::is_default_par_traits<chunk_tr_t>() && is_identity_proj_v<Proj>) {
		ctx<InIt, OutIt, std::decay_t<F>> c(first, std::move(out), std::forward<F>(f));
		dispatch_map<min_sz, max_align>(
			tr, n, static_cast<void*>(&c),
			&map2_thunk<Algo, default_tr_t, InIt, OutIt, 1, 1, std::decay_t<F>>);
	}
	else {
		ctx<InIt, OutIt, std::decay_t<F>, std::decay_t<Proj>> c(
			first, std::move(out), std::forward<F>(f), std::forward<Proj>(proj));
		dispatch_map<min_sz, max_align>(
			tr, n, static_cast<void*>(&c),
			&map2_thunk<Algo, chunk_tr_t, InIt, OutIt, a0, a1, std::decay_t<F>, std::decay_t<Proj>>);
	}
}

template <template <class> class Algo, class TraitsObj, class InIt1, class InIt2, class OutIt,
	class Proj1, class Proj2, class F>
raze_always_inline void map3_proj2(
	const TraitsObj& tr, InIt1 first1, InIt2 first2, OutIt out, sizetype n,
	Proj1&& proj1, Proj2&& proj2, F&& f
) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype a0 = options::alignment_of<TraitsObj, 0, 3>();
	constexpr sizetype a1 = options::alignment_of<TraitsObj, 1, 3>();
	constexpr sizetype a2 = options::alignment_of<TraitsObj, 2, 3>();
	constexpr sizetype max_a01   = (a0 > a1) ? a0 : a1;
	constexpr sizetype max_align = (max_a01 > a2) ? max_a01 : a2;
	constexpr sizetype s0 = sizeof(std::iter_value_t<InIt1>);
	constexpr sizetype s1 = sizeof(std::iter_value_t<InIt2>);
	constexpr sizetype s2 = sizeof(std::iter_value_t<OutIt>);
	constexpr sizetype min_s01 = (s0 < s1) ? s0 : s1;
	constexpr sizetype min_sz  = (min_s01 < s2) ? min_s01 : s2;

	if constexpr (options::is_default_par_traits<chunk_tr_t>() &&
		is_identity_proj_v<Proj1> && is_identity_proj_v<Proj2>)
	{
		ctx<InIt1, InIt2, OutIt, std::decay_t<F>> c(first1, std::move(first2), std::move(out), std::forward<F>(f));
		dispatch_map<min_sz, max_align>(
			tr, n, static_cast<void*>(&c),
			&map3_thunk<Algo, default_tr_t, InIt1, InIt2, OutIt, 1, 1, 1, std::decay_t<F>>);
	}
	else {
		ctx<InIt1, InIt2, OutIt, std::decay_t<F>, std::decay_t<Proj1>, std::decay_t<Proj2>> c(
			first1, std::move(first2), std::move(out),
			std::forward<F>(f), std::forward<Proj1>(proj1), std::forward<Proj2>(proj2));
		dispatch_map<min_sz, max_align>(
			tr, n, static_cast<void*>(&c),
			&map3_thunk<Algo, chunk_tr_t, InIt1, InIt2, OutIt, a0, a1, a2,
				std::decay_t<F>, std::decay_t<Proj1>, std::decay_t<Proj2>>);
	}
}

template <template <class> class Algo, class TraitsObj, class T, class It, class CombineOp, class Proj, class... Args>
raze_always_inline void reduce1_proj(
	const TraitsObj& tr, It first, sizetype n, T& init, CombineOp&& combine_op, Proj&& proj, Args&&... args
) noexcept {
	using chunk_tr_t = std::remove_cvref_t<decltype(options::drop_par(tr))>;
	constexpr sizetype req_align = options::alignment_of<TraitsObj, 0, 1>();
	constexpr sizetype elem_sz   = sizeof(std::iter_value_t<It>);

	if constexpr (options::is_default_par_traits<chunk_tr_t>() && is_identity_proj_v<Proj>) {
		reduce1_chunk<Algo, default_tr_t, It, 1, std::decay_t<Args>...> chunk(first, std::forward<Args>(args)...);
		dispatch_reduce_run<T, elem_sz, req_align>(
			tr, n, chunk, init, std::forward<CombineOp>(combine_op));
	}
	else {
		reduce1_chunk<Algo, chunk_tr_t, It, req_align, std::decay_t<Args>..., std::decay_t<Proj>> chunk(
			first, std::forward<Args>(args)..., std::forward<Proj>(proj));
		dispatch_reduce_run<T, elem_sz, req_align>(
			tr, n, chunk, init, std::forward<CombineOp>(combine_op));
	}
}

template <class T, sizetype ElemSz, sizetype AlignBytes,
	class TraitsObj, class ChunkFn, class CombineOp>
raze_always_inline bool reduce_if_large(
	const TraitsObj& tr, sizetype n, ChunkFn&& chunk_fn, T& init, CombineOp&& combine_op
) noexcept {
	static_assert(concurrency::cache_line_size == 64);
	constexpr bool has_pool = std::remove_cvref_t<TraitsObj>::contains(options::pool_key);
	if constexpr (options::has_static_threads<TraitsObj>() && options::has_static_grain_size<TraitsObj>()) {
		return concurrency::parallel_executor::parallel_reduce_if_large<
			T, options::get_threads<TraitsObj>(), options::get_grain_size<TraitsObj>(),
			ElemSz, AlignBytes, has_pool>(
			options::get_pool(tr), n, std::forward<ChunkFn>(chunk_fn), init, std::forward<CombineOp>(combine_op));
	}
	else {
		if (n == 0)
			return true;

		if constexpr (options::is_static_single_thread<TraitsObj>()) {
			return false;
		}
		else {
			const sizetype req_grain   = options::get_grain_size(tr);
			const sizetype req_threads = options::get_threads(tr);
			const sizetype eff_grain   = (req_grain > 0) ? req_grain : sizetype{ 2048 };
			if (n <= eff_grain || req_threads == 1)
				return false;

			const auto desc = concurrency::parallel_desc::make(
				req_threads, eff_grain, ElemSz, AlignBytes);
			if constexpr (concurrency::parallel_executor::__use_stateless_val_reduce<T, CombineOp>) {
				concurrency::parallel_executor::__dispatch_reduce_desc<T, has_pool>(
					options::get_pool(tr), n, &desc, chunk_fn, init, combine_op);
			}
			else {
				T acc = std::move(init);
				concurrency::parallel_executor::__dispatch_reduce_desc<T, has_pool>(
					options::get_pool(tr), n, &desc, chunk_fn, acc, combine_op);
				init = std::move(acc);
			}
			return true;
		}
	}
}

} // namespace raze::par
#endif
