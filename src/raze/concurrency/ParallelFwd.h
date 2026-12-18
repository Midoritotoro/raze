#pragma once

#include <raze/Types.h>
#include <src/raze/compatibility/Compatibility.h>

#include <iterator>
#include <ranges>
#include <type_traits>

namespace raze::par {

template <class It>
concept writable_it = std::random_access_iterator<It> && std::is_reference_v<std::iter_reference_t<It>>;

template <class It, class Sent>
concept can_iter = writable_it<It> && std::sized_sentinel_for<Sent, It>;

template <class R>
concept can_range = std::ranges::random_access_range<R> && std::ranges::sized_range<R> &&
	writable_it<std::ranges::iterator_t<R>>;

template <class It, class Sent>
concept can_read_iter = std::random_access_iterator<It> && std::sized_sentinel_for<Sent, It>;

template <class R>
concept can_read_range = std::ranges::random_access_range<R> && std::ranges::sized_range<R>;

template <class It1, class It2>
raze_nodiscard raze_always_inline bool disjoint_or_same(It1 first, It2 out, sizetype n) noexcept;

template <template <class> class Algo, sizetype ElemSz, class TraitsObj, class It, class... Args>
raze_always_inline void map1(const TraitsObj& tr, It first, sizetype n, Args&&... args) noexcept;

template <template <class> class Algo, class TraitsObj, class It, class Proj, class... Args>
raze_always_inline void map1_proj(const TraitsObj& tr, It first, sizetype n, Proj&& proj, Args&&... args) noexcept;

template <template <class> class Algo, class TraitsObj, class It, class Proj, class F>
raze_always_inline std::decay_t<F> map1_proj_ret(const TraitsObj& tr, It first, sizetype n, Proj&& proj, F&& f) noexcept;

template <template <class> class Algo, class TraitsObj, class InIt, class OutIt>
raze_always_inline void map2(const TraitsObj& tr, InIt first, OutIt out, sizetype n) noexcept;

template <template <class> class Algo, class TraitsObj, class InIt, class OutIt, class Proj, class F>
raze_always_inline void map2_proj(const TraitsObj& tr, InIt first, OutIt out, sizetype n, Proj&& proj, F&& f) noexcept;

template <template <class> class Algo, class TraitsObj, class InIt1, class InIt2, class OutIt,
	class Proj1, class Proj2, class F>
raze_always_inline void map3_proj2(
	const TraitsObj& tr, InIt1 first1, InIt2 first2, OutIt out, sizetype n,
	Proj1&& proj1, Proj2&& proj2, F&& f) noexcept;

template <template <class> class Algo, class TraitsObj, class T, class It, class CombineOp, class Proj, class... Args>
raze_always_inline void reduce1_proj(
	const TraitsObj& tr, It first, sizetype n, T& init, CombineOp&& combine_op, Proj&& proj, Args&&... args) noexcept;

template <class T, sizetype ElemSz, class TraitsObj, class ChunkFn, class CombineOp>
raze_always_inline bool reduce_if_large(
	const TraitsObj& tr, sizetype n, ChunkFn&& chunk_fn, T& init, CombineOp&& combine_op) noexcept;

} // namespace raze::par

