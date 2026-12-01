#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDLASTINDEXIF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype N, class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype find_last_index_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    sizetype result = N;
    ((static_cast<bool>(invoke(pred, adl_get<N - 1 - Is>(std::forward<T>(t))))
        ? (result = N - 1 - Is, true) : false) || ...);
    return result;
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

#else
#  undef __RAZE_HDR_ENTER__
#endif
