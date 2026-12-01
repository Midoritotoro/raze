#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype find_index_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    sizetype result = size_v<T>;
    static_cast<void>(((static_cast<bool>(invoke(pred, adl_get<Is>(std::forward<T>(t))))
        ? (result = Is, true) : false) || ...));
    return result;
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

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
