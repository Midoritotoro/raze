#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_NONEOF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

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

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
