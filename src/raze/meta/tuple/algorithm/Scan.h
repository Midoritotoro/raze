#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_SCAN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto inc_scan_l(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == size_v<T>) return meta::make_tuple(std::move(acc)..., std::move(cur));
    else {
        auto next = invoke(op, cur, adl_get<I>(std::forward<T>(t)));
        return inc_scan_l<I + 1>(op, std::forward<T>(t), std::move(next),
            std::move(acc)..., std::move(cur));
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto exc_scan_l(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I + 1 == size_v<T>) return meta::make_tuple(std::move(acc)..., std::move(cur));
    else {
        auto next = invoke(op, cur, __adl_get<I>(std::forward<T>(t)));
        return exc_scan_l<I + 1>(op, std::forward<T>(t), std::move(next),
            std::move(acc)..., std::move(cur));
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto inc_scan_r(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == 0) return meta::make_tuple(std::move(cur), std::move(acc)...);
    else {
        auto next = invoke(op, adl_get<I - 1>(std::forward<T>(t)), cur);
        return inc_scan_r<I - 1>(op, std::forward<T>(t), std::move(next),
            std::move(cur), std::move(acc)...);
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto exc_scan_r(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == 0) return meta::make_tuple(std::move(cur), std::move(acc)...);
    else {
        auto next = invoke(op, adl_get<I>(std::forward<T>(t)), cur);
        return exc_scan_r<I - 1>(op, std::forward<T>(t), std::move(next),
            std::move(cur), std::move(acc)...);
    }
}


/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right inclusive prefix scan of `t` under `op`.
 *
 * For `t = (a, b, c)`, produces `(a, op(a, b), op(op(a, b), c))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @return `tuple` of inclusive prefix accumulations.
 */
template <class Op, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_left(Op&& op, T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else {
        auto first = adl_get<0>(std::forward<T>(t));
        return inc_scan_l<1>(op, std::forward<T>(t), std::move(first));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right inclusive prefix scan of `t` seeded with `init`.
 *
 * For `t = (a, b)`, produces `(op(init, a), op(op(init, a), b))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of seeded inclusive prefix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_left(Op&& op, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else {
        auto first = invoke(op, std::forward<Init>(init), adl_get<0>(std::forward<T>(t)));
        return inc_scan_l<1>(op, std::forward<T>(t), std::move(first));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right exclusive prefix scan of `t` seeded with `init`.
 *
 * For `t = (a, b, c)`, produces `(init, op(init, a), op(op(init, a), b))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of exclusive prefix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto exclusive_scan_left(Op&& op, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return exc_scan_l<0>(op, std::forward<T>(t), std::forward<Init>(init));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left inclusive suffix scan of `t` under `op`.
 *
 * For `t = (a, b, c)`, produces `(op(a, op(b, c)), op(b, c), c)`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @return `tuple` of inclusive suffix accumulations.
 */
template <class Op, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_right(Op&& op, T&& t) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else {
        auto last = adl_get<n - 1>(std::forward<T>(t));
        return inc_scan_r<n - 1>(op, std::forward<T>(t), std::move(last));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left inclusive suffix scan of `t` seeded with `init`.
 *
 * For `t = (a, b)`, produces `(op(a, op(b, init)), op(b, init))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of seeded inclusive suffix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_right(Op&& op, T&& t, Init&& init) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else {
        auto last = invoke(op, adl_get<n - 1>(std::forward<T>(t)), std::forward<Init>(init));
        return inc_scan_r<n - 1>(op, std::forward<T>(t), std::move(last));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left exclusive suffix scan of `t` seeded with `init`.
 *
 * For `t = (a, b, c)`, produces `(op(b, op(c, init)), op(c, init), init)`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of exclusive suffix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto exclusive_scan_right(Op&& op, T&& t, Init&& init) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else return exc_scan_r<n - 1>(op, std::forward<T>(t), std::forward<Init>(init));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
