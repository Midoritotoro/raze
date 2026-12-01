#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_FILTER_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype N>
struct partition_table {
    sizetype cut = 0;
    sizetype idx[N + 1]{};
};

template <sizetype N>
struct index_table {
    sizetype count = 0;
    sizetype idx[N + 1]{};
};

template <template <class> class Pred, tuple_like T>
consteval auto build_partition_table() noexcept {
    constexpr sizetype n = size_v<T>;
    partition_table<n> tbl{};

    [&] <sizetype ... Is> (std::index_sequence<Is...>) {
        sizetype p = 0;
        ((Pred<element_t<Is, T>>::value ? (tbl.idx[p++] = Is, 0) : 0), ...);
        tbl.cut = p;
        ((!Pred<element_t<Is, T>>::value ? (tbl.idx[p++] = Is, 0) : 0), ...);
    }(std::make_index_sequence<n>{});

    return tbl;
}

template <tuple_like T>
consteval auto build_adjacent_unique_table() noexcept {
    constexpr sizetype n = size_v<T>;
    index_table<n> tbl{};

    if constexpr (n > 0) {
        tbl.idx[tbl.count++] = 0;

        [&] <sizetype ... Is> (std::index_sequence<Is...>) {
            ((!std::is_same_v<element_t<Is, T>, element_t<Is + 1, T>>
                ? (tbl.idx[tbl.count++] = Is + 1, 0) : 0), ...);
        }(std::make_index_sequence<n - 1>{});
    }

    return tbl;
}

template <tuple_like T>
consteval auto build_dedup_table() noexcept {
    constexpr sizetype n = size_v<T>;
    index_table<n> tbl{};

    auto add_if_new = [&] <sizetype I> () {
        bool dup = false;

        [&] <sizetype ... Prev> (std::index_sequence<Prev...>) {
            dup = (std::is_same_v<element_t<I, T>, element_t<Prev, T>> || ...);
        }(std::make_index_sequence<I>{});

        if (!dup) tbl.idx[tbl.count++] = I;
    };

    [&] <sizetype ... Is> (std::index_sequence<Is...>) {
        (add_if_new.template operator() < Is > (), ...);
    }(std::make_index_sequence<n>{});

    return tbl;
}

template <auto Tbl, sizetype Offset, class T, sizetype ... Is>
raze_always_inline constexpr auto filter_take_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<element_t<Tbl.idx[Offset + Is], T>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Tbl.idx[Offset + Is]>(std::forward<T>(t)))
}

template <auto Tbl, sizetype Offset, class T, sizetype ... Is>
raze_always_inline constexpr auto filter_take_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<Tbl.idx[Offset + Is]>(std::forward<T>(t))...);
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Extracts all elements of `t` whose declared element type satisfies `Pred<E>::value` in a single flat pass.
 * @tparam Pred Unary type-trait template exposing `static constexpr bool value`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing only the matching elements in their original relative order.
 */
template <template <class> class Pred, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto filter(T&& t) {
    constexpr auto tbl = build_partition_table<Pred, T>();
    return filter_take_impl<tbl, 0>(std::make_index_sequence<tbl.cut>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Creates a zero-copy forwarding-reference view of elements in `t` satisfying `Pred<E>::value`.
 * @tparam Pred Unary type-trait template exposing `static constexpr bool value`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to the matching elements.
 */
template <template <class> class Pred, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto filter_ref(T&& t) noexcept {
    constexpr auto tbl = build_partition_table<Pred, T>();
    return filter_take_ref_impl<tbl, 0>(std::make_index_sequence<tbl.cut>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Extracts all elements of `t` whose declared element type does not satisfy `Pred<E>::value`.
 * @tparam Pred Unary type-trait template exposing `static constexpr bool value`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing only the non-matching elements in their original relative order.
 */
template <template <class> class Pred, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto filter_not(T&& t) {
    constexpr auto tbl = build_partition_table<Pred, T>();
    constexpr sizetype rest = size_v<T> -tbl.cut;

    return filter_take_impl<tbl, tbl.cut>(std::make_index_sequence<rest>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Creates a zero-copy forwarding-reference view of elements in `t` not satisfying `Pred<E>::value`.
 * @tparam Pred Unary type-trait template exposing `static constexpr bool value`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to the non-matching elements.
 */
template <template <class> class Pred, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto filter_not_ref(T&& t) noexcept {
    constexpr auto tbl = build_partition_table<Pred, T>();
    constexpr sizetype rest = size_v<T> -tbl.cut;

    return filter_take_ref_impl<tbl, tbl.cut>(std::make_index_sequence<rest>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Partitions `t` into a 2-tuple `(matching, non_matching)` according to compile-time type predicate `Pred<E>::value`.
 *
 * Move-safe: each element of `t` is forwarded exactly once into either the first or second partition.
 *
 * @tparam Pred Unary type-trait template exposing `static constexpr bool value`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return 2-element `tuple` of `(matching_tuple, non_matching_tuple)`.
 */
template <template <class> class Pred, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto partition(T&& t) {
    constexpr auto tbl = build_partition_table<Pred, T>();

    return meta::make_tuple(
        filter_take_impl<tbl, 0>(std::make_index_sequence<tbl.cut>{}, std::forward<T>(t)),
        filter_take_impl<tbl, tbl.cut>(std::make_index_sequence<size_v<T> -tbl.cut>{}, std::forward<T>(t)));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Removes consecutive elements with identical declared types (analogous to `std::unique` on types), keeping the first element of each run.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` with adjacent duplicate types collapsed.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto unique_types(T&& t) {
    constexpr auto tbl = build_adjacent_unique_table<T>();
    return filter_take_impl<tbl, 0>(std::make_index_sequence<tbl.count>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_filter
 * @brief Removes all globally duplicate element types from `t`, retaining only the first occurrence of each distinct type.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing at most one element per distinct type in `T`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto dedup_types(T&& t) {
    constexpr auto tbl = build_dedup_table<T>();
    return filter_take_impl<tbl, 0>(std::make_index_sequence<tbl.count>{}, std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END   
#else
#  undef __RAZE_HDR_ENTER__
#endif
