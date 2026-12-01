#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FOREACH_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr void for_each_step(F& f, T&& t, Ts&& ... ts) {
    invoke(f, adl_get<I>(std::forward<T>(t)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr void for_each_index_step(F& f, T&& t, Ts&& ... ts) {
    invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr void for_each_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    (for_each_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...), ...);
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr void for_each_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    (for_each_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...), ...);
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr void for_each_index_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    (for_each_index_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...), ...);
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr void for_each_index_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    (for_each_index_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...), ...);
}

template <class F, class T, sizetype ... Is>
raze_always_inline constexpr void adjacent_for_each_impl(std::index_sequence<Is...>, F& f, T&& t) {
    (static_cast<void>(invoke(f, adl_get<Is>(std::forward<T>(t)), adl_get<Is + 1>(std::forward<T>(t)))), ...);
}

template <sizetype N, class F, class T, sizetype ... Is>
raze_always_inline constexpr void adjacent_for_each_reversed_impl(std::index_sequence<Is...>, F& f, T&& t) {
    (static_cast<void>(invoke(f, adl_get<N - 2 - Is>(std::forward<T>(t)),
        adl_get<N - 1 - Is>(std::forward<T>(t)))), ...);
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f` on corresponding elements across one or more equal-size `tuple_like` objects in ascending index order (`0 .. N-1`).
 * @tparam F Callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param f Callable invoked for each element index.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_always_inline constexpr void for_each(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    if constexpr (size_v<T> > 0) {
        for_each_impl(std::make_index_sequence<size_v<T>>{}, f,
            std::forward<T>(t), std::forward<Ts>(ts)...);
    }
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f` on corresponding elements across one or more equal-size `tuple_like` objects in reverse index order (`N-1 .. 0`).
 * @tparam F Callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param f Callable invoked for each element index in reverse order.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_always_inline constexpr void for_each_reversed(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    if constexpr (size_v<T> > 0) {
        for_each_reversed_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, f,
            std::forward<T>(t), std::forward<Ts>(ts)...);
    }
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f(index<I>, get<I>(t), get<I>(ts)...)` for each `I` from `0` to `N-1`.
 * @tparam F Callable accepting `(index_t<I>, member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param f Callable invoked with the compile-time `index<I>` tag and corresponding elements.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_always_inline constexpr void for_each_index(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    if constexpr (size_v<T> > 0) {
        for_each_index_impl(std::make_index_sequence<size_v<T>>{}, f,
            std::forward<T>(t), std::forward<Ts>(ts)...);
    }
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f(index<I>, get<I>(t), get<I>(ts)...)` in reverse index order (`N-1` down to `0`).
 * @tparam F Callable accepting `(index_t<I>, member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param f Callable invoked with the compile-time `index<I>` tag and corresponding elements.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_always_inline constexpr void for_each_index_reversed(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    if constexpr (size_v<T> > 0) {
        for_each_index_reversed_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, f,
            std::forward<T>(t), std::forward<Ts>(ts)...);
    }
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f(get<I>(t), get<I + 1>(t))` for every adjacent element pair from `I = 0` to `N - 2`.
 *
 * Does nothing if `size_v<T> < 2`.
 *
 * @tparam F Binary callable type.
 * @tparam T A `tuple_like` type.
 * @param f Callable invoked on each consecutive pair.
 * @param t Source tuple-like object.
 */
template <class F, tuple_like T>
raze_always_inline constexpr void adjacent_for_each(F&& f, T&& t) {
    if constexpr (size_v<T> >= 2)
        adjacent_for_each_impl(std::make_index_sequence<size_v<T> - 1>{}, f, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Invokes `f(get<I>(t), get<I + 1>(t))` for every adjacent pair in reverse order (`I = N - 2` down to `0`).
 *
 * Does nothing if `size_v<T> < 2`.
 *
 * @tparam F Binary callable type.
 * @tparam T A `tuple_like` type.
 * @param f Callable invoked on each consecutive pair from right to left.
 * @param t Source tuple-like object.
 */
template <class F, tuple_like T>
raze_always_inline constexpr void adjacent_for_each_reversed(F&& f, T&& t) {
    if constexpr (size_v<T> >= 2)
        adjacent_for_each_reversed_impl<size_v<T>>(std::make_index_sequence<size_v<T> - 1>{}, f, std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
