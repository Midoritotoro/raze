#if !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCEPARALLEL_H_)
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_REDUCEPARALLEL_H_ 1

#include <src/raze/algorithm/AdvanceBytes.h>
#include <src/raze/algorithm/numeric/ReduceTraits.h>
#include <src/raze/concurrency/ParallelDispatch.h>

#include <concepts>
#include <iterator>
#include <type_traits>
#include <utility>

namespace raze::par {

template <template <class> class Algo, bool Vectorizable, algorithm::reduce_op Kind,
	class ParTraits, class It, class T, class BinaryOp>
raze_always_inline void numeric_reduce(
	const ParTraits& tr, It first, sizetype count, T& init, BinaryOp& op)
{
	using diff_t = std::iter_difference_t<It>;
	using elem_t = std::iter_value_t<It>;
	constexpr sizetype elem_sz   = sizeof(elem_t);
	constexpr sizetype req_align = options::alignment_of<ParTraits, 0, 1>();
	const auto chunk_tr = options::drop_par(tr);
	const auto last     = first + static_cast<diff_t>(count);

	if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>) {
		init = options::rebind_algo<Algo>(chunk_tr)(first, last, std::move(init), op);
		return;
	}

	auto op_copy = op;
	const bool ran = par::reduce_if_large<T, elem_sz, req_align>(
		tr, count,
		[first, op_copy, chunk_tr](sizetype off, sizetype cnt) -> T {
			auto local_op = op_copy;
			if constexpr (Vectorizable)
				return par::invoke_chunk1<Algo, req_align, elem_sz>(
					chunk_tr, off,
					first + static_cast<diff_t>(off), first + static_cast<diff_t>(off + cnt),
					algorithm::reduce_identity<Kind, std::remove_cvref_t<T>>(), local_op);
			else {
				T acc = static_cast<T>(first[static_cast<diff_t>(off)]);
				for (sizetype i = 1; i < cnt; ++i)
					acc = algorithm::invoke(local_op, std::move(acc), first[static_cast<diff_t>(off + i)]);
				return acc;
			}
		},
		init, op);

	if (!ran) init = options::rebind_algo<Algo>(chunk_tr)(first, last, std::move(init), op);
}

template <template <class> class Algo, bool Vectorizable, algorithm::reduce_op Kind,
	class ParTraits, class It, class T, class ReduceOp, class TransformOp>
raze_always_inline void numeric_transform_reduce(
	const ParTraits& tr, It first, sizetype count, T& init, ReduceOp& red, TransformOp& trans)
{
	using diff_t = std::iter_difference_t<It>;
	using elem_t = std::iter_value_t<It>;
	constexpr sizetype elem_sz   = sizeof(elem_t);
	constexpr sizetype req_align = options::alignment_of<ParTraits, 0, 1>();
	const auto chunk_tr = options::drop_par(tr);
	const auto last     = first + static_cast<diff_t>(count);

	if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>) {
		init = options::rebind_algo<Algo>(chunk_tr)(first, last, std::move(init), red, trans);
		return;
	}

	auto red_copy   = red;
	auto trans_copy = trans;
	const bool ran = par::reduce_if_large<T, elem_sz, req_align>(
		tr, count,
		[first, red_copy, trans_copy, chunk_tr](sizetype off, sizetype cnt) -> T {
			auto local_red   = red_copy;
			auto local_trans = trans_copy;
			if constexpr (Vectorizable)
				return par::invoke_chunk1<Algo, req_align, elem_sz>(
					chunk_tr, off,
					first + static_cast<diff_t>(off), first + static_cast<diff_t>(off + cnt),
					algorithm::reduce_identity<Kind, std::remove_cvref_t<T>>(), local_red, local_trans);
			else {
				T acc = static_cast<T>(algorithm::invoke(local_trans, first[static_cast<diff_t>(off)]));
				for (sizetype i = 1; i < cnt; ++i)
					acc = algorithm::invoke(local_red, std::move(acc),
						algorithm::invoke(local_trans, first[static_cast<diff_t>(off + i)]));
				return acc;
			}
		},
		init, red);

	if (!ran) init = options::rebind_algo<Algo>(chunk_tr)(first, last, std::move(init), red, trans);
}

template <template <class> class Algo, bool Vectorizable, algorithm::reduce_op Kind,
	class ParTraits, class It1, class It2, class T, class ReduceOp, class TransformOp>
raze_always_inline void numeric_transform_reduce(
	const ParTraits& tr, It1 first1, It2 first2, sizetype count, T& init, ReduceOp& red, TransformOp& trans)
{
	using d1_t = std::iter_difference_t<It1>;
	using d2_t = std::iter_difference_t<It2>;
	constexpr sizetype s1        = sizeof(std::iter_value_t<It1>);
	constexpr sizetype s2        = sizeof(std::iter_value_t<It2>);
	constexpr sizetype a0        = options::alignment_of<ParTraits, 0, 2>();
	constexpr sizetype a1        = options::alignment_of<ParTraits, 1, 2>();
	constexpr sizetype max_align = (a0 > a1) ? a0 : a1;
	const auto chunk_tr = options::drop_par(tr);
	const auto last1    = first1 + static_cast<d1_t>(count);
	const auto last2    = first2 + static_cast<d2_t>(count);

	if constexpr (options::is_strict<ParTraits>() && std::floating_point<std::remove_cvref_t<T>>) {
		init = options::rebind_algo<Algo>(chunk_tr)(
			first1, last1, first2, last2, std::move(init), red, trans);
		return;
	}

	auto red_copy   = red;
	auto trans_copy = trans;
	const bool ran = par::reduce_if_large<T, (s1 < s2 ? s1 : s2), max_align>(
		tr, count,
		[first1, first2, red_copy, trans_copy, chunk_tr](sizetype off, sizetype cnt) -> T {
			auto local_red   = red_copy;
			auto local_trans = trans_copy;
			if constexpr (Vectorizable)
				return par::invoke_chunk2<Algo, a0, a1, s1, s2>(
					chunk_tr, off,
					first1 + static_cast<d1_t>(off), first1 + static_cast<d1_t>(off + cnt),
					first2 + static_cast<d2_t>(off), first2 + static_cast<d2_t>(off + cnt),
					algorithm::reduce_identity<Kind, std::remove_cvref_t<T>>(), local_red, local_trans);
			else {
				T acc = static_cast<T>(algorithm::invoke(local_trans,
					first1[static_cast<d1_t>(off)], first2[static_cast<d2_t>(off)]));
				for (sizetype i = 1; i < cnt; ++i)
					acc = algorithm::invoke(local_red, std::move(acc),
						algorithm::invoke(local_trans,
							first1[static_cast<d1_t>(off + i)], first2[static_cast<d2_t>(off + i)]));
				return acc;
			}
		},
		init, red);

	if (!ran)
		init = options::rebind_algo<Algo>(chunk_tr)(
			first1, last1, first2, last2, std::move(init), red, trans);
}

} // namespace raze::par
#endif
