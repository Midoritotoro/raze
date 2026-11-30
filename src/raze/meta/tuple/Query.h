#pragma once

#include <src/raze/meta/tuple/Traits.h>


__RAZE_META_NAMESPACE_BEGIN

template <class Pred, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr bool any_of_pred_impl(std::index_sequence<Is...>, Pred& pred, T&& t, Ts&& ... ts) {
    return (pred_step<Is>(pred, std::forward<T>(t), std::forward<Ts>(ts)...) || ...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr bool any_of_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return (static_cast<bool>(adl_get<Is>(std::forward<T>(t))) || ...);
}

template <sizetype N, class Pred, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr bool any_of_rev_pred_impl(std::index_sequence<Is...>, Pred& pred, T&& t, Ts&& ... ts) {
    return (pred_step<N - 1 - Is>(pred, std::forward<T>(t), std::forward<Ts>(ts)...) || ...);
}

template <sizetype N, class T, sizetype ... Is>
raze_always_inline constexpr bool any_of_rev_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return (static_cast<bool>(adl_get<N - 1 - Is>(std::forward<T>(t))) || ...);
}

template <class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype count_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    return ((static_cast<bool>(invoke(pred, adl_get<Is>(std::forward<T>(t))))
        ? sizetype{ 1 } : sizetype{ 0 }) + ... + sizetype{ 0 });
}

template <class T, sizetype ... Is>
raze_always_inline constexpr sizetype count_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return ((static_cast<bool>(adl_get<Is>(std::forward<T>(t)))
        ? sizetype{ 1 } : sizetype{ 0 }) + ... + sizetype{ 0 });
}

template <class Value>
struct equal_to_val_pred {
    const Value& _v;

    template <class Elem>
    raze_always_inline constexpr bool operator()(const Elem& elem) const {
        if constexpr (requires { { elem == _v } -> std::convertible_to<bool>; }) return static_cast<bool>(elem == _v);
        else return false;
    }
};

template <class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype find_index_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    sizetype result = size_v<T>;
    static_cast<void>(((static_cast<bool>(invoke(pred, adl_get<Is>(std::forward<T>(t))))
        ? (result = Is, true) : false) || ...));
    return result;
}

template <sizetype N, class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype find_last_index_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    sizetype result = N;
    ((static_cast<bool>(invoke(pred, adl_get<N - 1 - Is>(std::forward<T>(t))))
        ? (result = N - 1 - Is, true) : false) || ...)s;
    return result;
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(elem)` evaluates to `true` for at least one element of `t` (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked on each element.
 * @return `true` if any element satisfies `pred` (`false` for empty tuples).
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr bool any_of(T&& t, Pred&& pred) {
    return any_of_pred_impl(std::make_index_sequence<size_v<T>>{}, pred, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(get<I>(t), get<I>(ts)...)` evaluates to `true` for at least one index across equal-size tuples (left-to-right, short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked on corresponding elements.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if any index position satisfies `pred` (`false` for empty tuples).
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr bool any_of(Pred&& pred, T&& t, Ts&& ... ts)
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
{
    return any_of_pred_impl(std::make_index_sequence<size_v<T>>{}, pred,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether at least one element of `t` is truthy (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if any element evaluates to `true` (`false` for empty tuples).
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool any_of(T&& t) {
    return any_of_truthy_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(elem)` evaluates to `true` for at least one element of `t` in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked from `size_v<T> - 1` down to `0`.
 * @return `true` if any element satisfies `pred` (`false` for empty tuples).
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr bool any_of_reversed(T&& t, Pred&& pred) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n == 0) return false;
    else return any_of_rev_pred_impl<n>(std::make_index_sequence<n>{}, pred, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether `pred(get<I>(t), get<I>(ts)...)` evaluates to `true` for at least one index in reverse order (short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked from `size_v<T> - 1` down to `0`.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if any index position satisfies `pred` (`false` for empty tuples).
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr bool any_of_reversed(Pred&& pred, T&& t, Ts&& ... ts) 
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
{
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return false;
    else return any_of_rev_pred_impl<n>(std::make_index_sequence<n>{}, pred,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether at least one element of `t` is truthy, evaluating in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if any element evaluates to `true` (`false` for empty tuples).
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool any_of_reversed(T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n == 0) return false;
    else return any_of_rev_truthy_impl<n>(std::make_index_sequence<n>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no element of `t` satisfies `pred` (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked on each element.
 * @return `true` if `!any_of(t, pred)`.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr bool none_of(T&& t, Pred&& pred) {
    return !meta::any_of(std::forward<T>(t), std::forward<Pred>(pred));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no index position across equal-size tuples satisfies `pred` (left-to-right, short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked on corresponding elements.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if `!any_of(pred, t, ts...)`.
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr bool none_of(Pred&& pred, T&& t, Ts&& ... ts)
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
{
    return !meta::any_of(std::forward<Pred>(pred), std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no element of `t` is truthy (left-to-right, short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if `!any_of(t)`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool none_of(T&& t) {
    return !meta::any_of(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no element of `t` satisfies `pred`, evaluating in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate invoked from right to left.
 * @return `true` if `!any_of_reversed(t, pred)`.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr bool none_of_reversed(T&& t, Pred&& pred) {
    return !meta::any_of_reversed(std::forward<T>(t), std::forward<Pred>(pred));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no index position across equal-size tuples satisfies `pred`, evaluating in reverse order (short-circuiting).
 * @tparam Pred Predicate callable accepting `(member_t<I, T>, member_t<I, Ts>...)`.
 * @tparam T First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types with the same size as `T`.
 * @param pred Predicate invoked from right to left.
 * @param t First tuple-like object.
 * @param ts Additional tuple-like objects.
 * @return `true` if `!any_of_reversed(pred, t, ts...)`.
 */
template <class Pred, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr bool none_of_reversed(Pred&& pred, T&& t, Ts&& ... ts)
    requires (!tuple_like<Pred>&& same_size_tuples<T, Ts...>)
{
    return !meta::any_of_reversed(std::forward<Pred>(pred), std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Checks whether no element of `t` is truthy, evaluating in reverse order (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `true` if `!any_of_reversed(t)`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr bool none_of_reversed(T&& t) {
    return !meta::any_of_reversed(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` satisfy unary predicate `pred`.
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate applied to each element.
 * @return Number of matching elements.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype count_if(T&& t, Pred&& pred) {
    return count_if_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t), pred);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` are contextually convertible to `true`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return Number of truthy elements.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr sizetype count(T&& t) {
    return count_truthy_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` compare equal to `v`.
 *
 * Heterogeneous elements whose type is not equality-comparable with `Value` safely evaluate to `false`
 * rather than failing to compile.
 *
 * @tparam T A `tuple_like` type.
 * @tparam Value Target value type.
 * @param t Source tuple-like object.
 * @param v Value to compare elements against.
 * @return Number of elements comparing equal to `v`.
 */
template <tuple_like T, class Value>
raze_nodiscard raze_always_inline constexpr sizetype count(T&& t, const Value& v) {
    return meta::count_if(std::forward<T>(t), equal_to_val_pred<Value>{ v });
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Finds the zero-based index of the first element in `t` satisfying `pred` (short-circuiting).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate tested from `0` to `size_v<T> - 1`.
 * @return Index of the first matching element, or `size_v<T>` if none matches.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype find_index_if(T&& t, Pred&& pred) {
    return find_index_if_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t), pred);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Alias for `find_index_if(t, pred)`.
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate tested from left to right.
 * @return Index of the first matching element, or `size_v<T>` if none matches.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype locate(T&& t, Pred&& pred) {
    return meta::find_index_if(std::forward<T>(t), std::forward<Pred>(pred));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Finds the zero-based index of the last element in `t` satisfying `pred` (short-circuiting from right to left).
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate tested from `size_v<T> - 1` down to `0`.
 * @return Index of the last matching element, or `size_v<T>` if none matches.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype find_last_index_if(T&& t, Pred&& pred) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return 0;
    else return find_last_index_if_impl<n>(std::make_index_sequence<n>{}, std::forward<T>(t), pred);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Alias for `find_last_index_if(t, pred)`.
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate tested from right to left.
 * @return Index of the last matching element, or `size_v<T>` if none matches.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype rlocate(T&& t, Pred&& pred) {
    return meta::find_last_index_if(std::forward<T>(t), std::forward<Pred>(pred));
}

__RAZE_META_NAMESPACE_END