#ifndef RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_
#define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_ZIP_H_
#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Reorder.h>

__RAZE_META_NAMESPACE_BEGIN

/**
 * @ingroup raze_meta_tuple_permute
 * @razeheader{raze/meta/Meta.h}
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

/// @cond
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
/// @endcond

/**
 * @ingroup raze_meta_tuple_permute
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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

/// @cond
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
/// @endcond

/**
 * @ingroup raze_meta_tuple_permute
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
 * @brief Zero-copy reference-view inverse of `zip` (alias for `transpose_ref`).
 * @tparam T A `tuple_like` of `tuple_like` rows.
 * @param t Source zipped tuple.
 * @return Tuple of unzipped column reference tuples.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto unzip_ref(T&& t) noexcept {
    return meta::transpose_ref(std::forward<T>(t));
}

/// @cond
template <sizetype K>
struct cartesian_coord {
    sizetype c[K]{};
};

template <sizetype Total, sizetype K>
struct cartesian_table {
    cartesian_coord<K> data[Total]{};
};

template <class ... Ts>
consteval auto build_cartesian_table() noexcept {
    constexpr sizetype k = sizeof...(Ts);
    constexpr sizetype total = (size_v<Ts> * ... * sizetype{ 1 });
    cartesian_table<total, k> out{};

    constexpr sizetype dims[k] = { size_v<Ts>... };

    for (sizetype n = 0; n < total; ++n) {
        sizetype rem = n;

        for (sizetype d = k; d-- > 0;) {
            out.data[n].c[d] = rem % dims[d];
            rem /= dims[d];
        }
    }

    return out;
}

template <auto Coords, sizetype Row, class ... Ts, sizetype ... Ds>
raze_always_inline constexpr auto cartesian_row_impl(std::index_sequence<Ds...>, Ts& ... ts) {
    return meta::make_tuple(adl_get<Coords.data[Row].c[Ds]>(nth_arg<Ds>(ts...))...);
}

template <auto Coords, sizetype K, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto cartesian_impl(std::index_sequence<Is...>, Ts& ... ts) {
    using ret_t = tuple<decltype(
        cartesian_row_impl<Coords, Is>(std::make_index_sequence<K>{}, ts...))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        cartesian_row_impl<Coords, Is>(std::make_index_sequence<K>{}, ts...))
}
/// @endcond

/**
 * @ingroup raze_meta_tuple_permute
 * @razeheader{raze/meta/Meta.h}
 * @brief Computes the lexicographical Cartesian product of zero or more `tuple_like` objects.
 *
 * Returns `tuple<>{}` if no tuples are supplied or if any input tuple is empty.
 *
 * @tparam Ts Zero or more `tuple_like` types.
 * @param ts Source tuple-like factors.
 * @return `tuple` of `sizeof...(Ts)`-tuples covering every combination in lexicographical order.
 */
template <tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto cartesian_product(Ts&& ... ts) {
    constexpr sizetype k = sizeof...(Ts);
    constexpr sizetype total = (k == 0) ? 0 : (size_v<Ts> * ... * sizetype{ 1 });

    if constexpr (total == 0) return tuple<>{};
    else return cartesian_impl<build_cartesian_table<Ts...>(), k>(std::make_index_sequence<total>{}, ts...);
}

__RAZE_META_NAMESPACE_END
#endif
