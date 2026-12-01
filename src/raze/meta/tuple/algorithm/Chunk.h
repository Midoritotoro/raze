#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_CHUNK_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Slice.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype K, sizetype N, class T, sizetype ... Is>
raze_always_inline constexpr auto chunks_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<decltype(meta::slice<Is * K, ((Is * K + K < N) ? (Is * K + K) : N)>(std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::slice<Is * K, ((Is * K + K < N) ? (Is * K + K) : N)>(std::forward<T>(t)))
}

template <sizetype K, sizetype N, class T, sizetype ... Is>
raze_always_inline constexpr auto chunks_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    using ret_t = tuple<decltype(meta::slice_ref<Is * K, ((Is * K + K < N) ? (Is * K + K) : N)>(std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::slice_ref<Is * K, ((Is * K + K < N) ? (Is * K + K) : N)>(std::forward<T>(t)))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Partitions `t` into consecutive non-overlapping chunks of up to `K` elements (the last chunk may be shorter).
 * @tparam K Chunk size (`K > 0`).
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of chunk tuples.
 */
template <sizetype K, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto chunks(T&& t)
    requires (K > 0)
{
    constexpr sizetype n = size_v<T>;
    constexpr sizetype num_chunks = (n + K - 1) / K;

    return chunks_impl<K, n>(std::make_index_sequence<num_chunks>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `chunks<K>(t)` accepting an `index_t<K>` tag.
 * @tparam K Chunk size (`K > 0`).
 * @tparam T A `non_empty_tuple_like` type.
 * @return `tuple` of chunk tuples.
 */
template <sizetype K, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto chunks(T&& t, index_t<K>)
    requires (K > 0)
{
    return meta::chunks<K>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Partitions `t` into consecutive zero-copy reference-tuple chunks of up to `K` elements.
 * @tparam K Chunk size (`K > 0`).
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of reference-tuple chunks.
 */
template <sizetype K, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto chunks_ref(T&& t) noexcept
    requires (K > 0)
{
    constexpr sizetype n = size_v<T>;
    constexpr sizetype num_chunks = (n + K - 1) / K;

    return chunks_ref_impl<K, n>(std::make_index_sequence<num_chunks>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `chunks_ref<K>(t)` accepting an `index_t<K>` tag.
 * @tparam K Chunk size (`K > 0`).
 * @tparam T A `non_empty_tuple_like` type.
 * @return `tuple` of reference-tuple chunks.
 */
template <sizetype K, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto chunks_ref(T&& t, index_t<K>) noexcept 
    requires (K > 0)
{
    return meta::chunks_ref<K>(std::forward<T>(t));
}

template <sizetype W, class T, sizetype ... Is>
raze_always_inline constexpr auto windows_impl(std::index_sequence<Is...>, T& t) {
    using ret_t = tuple<decltype(meta::slice<Is, Is + W>(t))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::slice<Is, Is + W>(t))
}

template <sizetype W, class T, sizetype ... Is>
raze_always_inline constexpr auto windows_ref_impl(std::index_sequence<Is...>, T& t) noexcept {
    using ret_t = tuple<decltype(meta::slice_ref<Is, Is + W>(t))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::slice_ref<Is, Is + W>(t))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Produces all overlapping contiguous sliding windows of width `W` over `t`.
 *
 * Copies elements safely even when `t` is an rvalue because elements are shared across adjacent windows.
 *
 * @tparam W Window width (`0 < W <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of `size_v<T> - W + 1` window tuples.
 */
template <sizetype W, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto windows(T&& t) 
    requires (W > 0 && W <= size_v<T>)
{
    constexpr sizetype num_windows = size_v<T> - W + 1;
    return windows_impl<W>(std::make_index_sequence<num_windows>{}, t);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `windows<W>(t)` accepting an `index_t<W>` tag.
 * @tparam W Window width (`0 < W <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of overlapping window tuples.
 */
template <sizetype W, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto windows(T&& t, index_t<W>)
    requires (W > 0 && W <= size_v<T>)
{
    return meta::windows<W>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Produces overlapping zero-copy reference-tuple sliding windows of width `W` over `t`.
 * @tparam W Window width (`0 < W <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of `size_v<T> - W + 1` reference-tuple windows.
 */
template <sizetype W, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto windows_ref(T&& t) noexcept
    requires (W > 0 && W <= size_v<T>)
{
    constexpr sizetype num_windows = size_v<T> - W + 1;
    return windows_ref_impl<W>(std::make_index_sequence<num_windows>{}, t);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `windows_ref<W>(t)` accepting an `index_t<W>` tag.
 * @tparam W Window width (`0 < W <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of overlapping reference-tuple windows.
 */
template <sizetype W, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto windows_ref(T&& t, index_t<W>) noexcept
    requires (W > 0 && W <= size_v<T>)
{
    return meta::windows_ref<W>(std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
