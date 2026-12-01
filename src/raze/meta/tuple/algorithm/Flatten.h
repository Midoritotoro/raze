#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FLATTEN_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__
 
#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Cat.h>

__RAZE_META_NAMESPACE_BEGIN

template <class V>
raze_always_inline constexpr decltype(auto) flatten_wrap(V&& v) {
    if constexpr (tuple_like<V>) return std::forward<V>(v);
    else return meta::make_tuple(std::forward<V>(v));
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto flatten_impl(std::index_sequence<Is...>, T&& t) {
    return meta::cat(flatten_wrap(adl_get<Is>(std::forward<T>(t)))...);
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Flattens one level of nested `tuple_like` elements inside `t`, preserving non-tuple elements as-is.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return Single-level flattened `tuple`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto flatten(T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return flatten_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto flatten_all(T&& t);

template <class V>
raze_always_inline constexpr auto flatten_all_wrap(V&& v) {
    if constexpr (tuple_like<V>) return meta::flatten_all(std::forward<V>(v));
    else return meta::make_tuple(std::forward<V>(v));
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto flatten_all_impl(std::index_sequence<Is...>, T&& t) {
    return meta::cat(flatten_all_wrap(adl_get<Is>(std::forward<T>(t)))...);
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Recursively flattens all nested `tuple_like` layers inside `t` into a single 1D `tuple`.
 * @tparam T A `tuple_like` type.
 * @param t Source arbitrarily nested tuple-like object.
 * @return Fully flattened `tuple` of non-tuple leaf elements.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto flatten_all(T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return flatten_all_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
