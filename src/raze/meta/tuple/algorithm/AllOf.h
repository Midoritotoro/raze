#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ALLOF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <class Pred, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr bool all_of_pred_impl(std::index_sequence<Is...>, Pred& pred, T&& t, Ts&& ... ts) {
    return (pred_step<Is>(pred, std::forward<T>(t), std::forward<Ts>(ts)...) && ...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr bool all_of_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return (static_cast<bool>(adl_get<Is>(std::forward<T>(t))) && ...);
}

template <sizetype N, class Pred, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr bool all_of_rev_pred_impl(std::index_sequence<Is...>, Pred& pred, T&& t, Ts&& ... ts) {
    return (pred_step<N - 1 - Is>(pred, std::forward<T>(t), std::forward<Ts>(ts)...) && ...);
}

template <sizetype N, class T, sizetype ... Is>
raze_always_inline constexpr bool all_of_rev_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return (static_cast<bool>(adl_get<N - 1 - Is>(std::forward<T>(t))) && ...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(elem)` evaluates to `true` for every element of `t` (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked on each element.
 * @return `true` if all elements satisfy `pred` (vacuously `true` for empty tuples).
 */
template <tuple_like T, class Pred> 
raze_always_inline constexpr bool all_of(T&& t, Pred&& pred) {
    return all_of_pred_impl(std::make_index_sequence<size_v<T>>{}, pred, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(get<I>(t), get<I>(ts)...)` evaluates to `true` across one or more equal-size tuples (left-to-right, short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked on corresponding elements.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if all index positions satisfy `pred` (vacuously `true` for empty tuples).
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
raze_always_inline constexpr bool all_of(Pred&& pred, T&& t, Ts&& ... ts) 
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
{
    return all_of_pred_impl(std::make_index_sequence<size_v<T>>{}, pred,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether every element of `t` is contextually convertible to `true` (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if all elements evaluate to `true` (vacuously `true` for empty tuples).
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool all_of(T&& t) {
    return all_of_truthy_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(elem)` evaluates to `true` for every element of `t` in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked from `size_v<T> - 1` down to `0`.
 * @return `true` if all elements satisfy `pred` (vacuously `true` for empty tuples).
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr bool all_of_reversed(T&& t, Pred&& pred) {
    if constexpr (size_v<T> == 0) return true;
    else return all_of_rev_pred_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, pred, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(get<I>(t), get<I>(ts)...)` evaluates to `true` across equal-size tuples in reverse order (short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked from `size_v<T> - 1` down to `0`.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if all index positions satisfy `pred` (vacuously `true` for empty tuples).
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr bool all_of_reversed(Pred&& pred, T&& t, Ts&& ... ts) {
    if constexpr (size_v<T> == 0) return true;
    else return all_of_rev_pred_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, pred,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether every element of `t` is truthy, evaluating in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if all elements evaluate to `true` (vacuously `true` for empty tuples).
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool all_of_reversed(T&& t) {
    if constexpr (size_v<T> == 0) return true;
    else return all_of_rev_truthy_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
