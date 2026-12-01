#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Tag-dispatched overload of `swap_adjacent_ref<GroupSize>(t)` accepting an `index_t<GroupSize>` tag.
 * @tparam GroupSize Block size in elements.
 * @tparam T A `tuple_like` type.
 * @return Reference `tuple` with adjacent groups swapped.
 */
template <sizetype GroupSize, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto swap_adjacent_ref(T&& t, index_t<GroupSize>) noexcept 
    requires (GroupSize > 0 && (size_v<T> % (2 * GroupSize) == 0))
{
    return meta::swap_adjacent_ref<GroupSize>(std::forward<T>(t));
}

template <sizetype I, class T0, class ... Ts>
raze_always_inline constexpr auto zip_row(T0&& t0, Ts&& ... ts) {
    return meta::make_tuple(adl_get<I>(std::forward<T0>(t0)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <sizetype I, class T0, class ... Ts>
raze_always_inline constexpr auto zip_ref_row(T0&& t0, Ts&& ... ts) noexcept {
    return meta::forward_as_tuple(adl_get<I>(std::forward<T0>(t0)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <class T0, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto zip_impl(std::index_sequence<Is...>, T0&& t0, Ts&& ... ts) {
    using ret_t = tuple<decltype(zip_row<Is>(std::forward<T0>(t0), std::forward<Ts>(ts)...))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, zip_row<Is>(std::forward<T0>(t0), std::forward<Ts>(ts)...))
}

template <class T0, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto zip_ref_impl(std::index_sequence<Is...>, T0&& t0, Ts&& ... ts) noexcept {
    using ret_t = tuple<decltype(zip_ref_row<Is>(std::forward<T0>(t0), std::forward<Ts>(ts)...))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, zip_ref_row<Is>(std::forward<T0>(t0), std::forward<Ts>(ts)...))
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Zips one or more equal-size `tuple_like` objects into a `tuple` of row tuples `(make_tuple(t0[i], ts[i]...)...)`.
 * @tparam T0 First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types of the same size as `T0`.
 * @param t0 First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of zipped row tuples.
 */
template <tuple_like T0, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto zip(T0&& t0, Ts&& ... ts) 
    requires (same_size_tuples<T0, Ts...>)
{
    return zip_impl(std::make_index_sequence<size_v<T0>>{}, std::forward<T0>(t0), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Zero-copy reference-view version of `zip(t0, ts...)`.
 * @tparam T0 First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types of the same size as `T0`.
 * @param t0 First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of reference-tuple rows.
 */
template <tuple_like T0, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto zip_ref(T0&& t0, Ts&& ... ts) noexcept 
    requires (same_size_tuples<T0, Ts...>)
{
    return zip_ref_impl(std::make_index_sequence<size_v<T0>>{}, std::forward<T0>(t0), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Zips `tuple_like` objects of potentially differing lengths, truncating to `min(size_v<T0>, size_v<Ts>...)`.
 * @tparam T0 First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types.
 * @param t0 First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of zipped row tuples with length equal to the shortest input.
 */
template <tuple_like T0, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto zip_min(T0&& t0, Ts&& ... ts) {
    constexpr sizetype min_n = [] {
        sizetype m = size_v<T0>;
        ((m = (size_v<Ts> < m) ? size_v<Ts> : m), ...);
        return m;
    }();

    return zip_impl(std::make_index_sequence<min_n>{},
        std::forward<T0>(t0), std::forward<Ts>(ts)...);
}

template <sizetype Col, class T, sizetype ... Is>
raze_always_inline constexpr auto transpose_col_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        adl_get<Col>(adl_get<Is>(std::forward<T>(t))))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Col>(adl_get<Is>(std::forward<T>(t))))
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto transpose_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<decltype(
        transpose_col_impl<Is>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        transpose_col_impl<Is>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t)))
}

template <sizetype Col, class T, sizetype ... Rows>
raze_always_inline constexpr auto transpose_ref_col_impl(std::index_sequence<Rows...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<Col>(adl_get<Rows>(std::forward<T>(t)))...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto transpose_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    using ret_t = tuple<decltype(
        transpose_ref_col_impl<Is>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        transpose_ref_col_impl<Is>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t)))
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Transposes a tuple of equal-length inner tuples (row-major to column-major).
 * @tparam T A `tuple_like` of `tuple_like` rows.
 * @param t Source matrix-like tuple.
 * @return Transposed `tuple` of column tuples (or `tuple<>{}` if `t` is empty).
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto transpose(T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return transpose_impl(std::make_index_sequence<size_v<element_t<0, T>>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Zero-copy reference-view transposition of a tuple of equal-length inner tuples.
 * @tparam T A `tuple_like` of `tuple_like` rows.
 * @param t Source matrix-like tuple.
 * @return Transposed `tuple` of column reference tuples.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto transpose_ref(T&& t) noexcept {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return transpose_ref_impl(std::make_index_sequence<size_v<element_t<0, T>>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Inverse of `zip`: unzips a tuple of row tuples into a tuple of column tuples (alias for `transpose`).
 * @tparam T A `tuple_like` of `tuple_like` rows.
 * @param t Source zipped tuple.
 * @return Tuple of unzipped column tuples.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto unzip(T&& t) {
    return meta::transpose(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_permute
 * @brief Zero-copy reference-view inverse of `zip` (alias for `transpose_ref`).
 * @tparam T A `tuple_like` of `tuple_like` rows.
 * @param t Source zipped tuple.
 * @return Tuple of unzipped column reference tuples.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto unzip_ref(T&& t) noexcept {
    return meta::transpose_ref(std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
