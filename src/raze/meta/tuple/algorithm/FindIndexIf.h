#ifndef RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_
#define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FINDINDEXIF_H_
#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

/// @cond
template <class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype find_index_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    sizetype result = size_v<T>;
    static_cast<void>(((static_cast<bool>(invoke(pred, adl_get<Is>(std::forward<T>(t))))
        ? (result = Is, true) : false) || ...));
    return result;
}
/// @endcond

/**
 * @ingroup raze_meta_tuple_query
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
#endif
