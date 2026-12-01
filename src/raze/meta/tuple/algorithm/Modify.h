#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_MODIFY_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Slice.h>

__RAZE_META_NAMESPACE_BEGIN

template <class T, class V, sizetype ... Is>
raze_always_inline constexpr auto push_front_impl(std::index_sequence<Is...>, T&& t, V&& v) {
    using ret_t = tuple<std::unwrap_ref_decay_t<V>, element_t<Is, T>...>;

    if constexpr (ret_t::is_direct_flat) return ret_t{ std::forward<V>(v), adl_get<Is>(std::forward<T>(t))... };
    else if constexpr (requires { typename ret_t::storage_type::is_leaf_storage; }) {
        return ret_t{ typename ret_t::storage_type{
            leaf<0, std::unwrap_ref_decay_t<V>>{ std::forward<V>(v) },
            leaf<Is + 1, element_t<Is, T>>{ adl_get<Is>(std::forward<T>(t)) }...
        } };
    }
    else return ret_t{ { std::forward<V>(v), adl_get<Is>(std::forward<T>(t))... } };
}

template <class T, class V, sizetype ... Is>
raze_always_inline constexpr auto push_back_impl(std::index_sequence<Is...>, T&& t, V&& v) {
    using ret_t = tuple<element_t<Is, T>..., std::unwrap_ref_decay_t<V>>;

    if constexpr (ret_t::is_direct_flat) return ret_t{ adl_get<Is>(std::forward<T>(t))..., std::forward<V>(v) };
    else if constexpr (requires { typename ret_t::storage_type::is_leaf_storage; }) {
        return ret_t{ typename ret_t::storage_type{
            leaf<Is, element_t<Is, T>>{ adl_get<Is>(std::forward<T>(t)) }...,
            leaf<sizeof...(Is), std::unwrap_ref_decay_t<V>>{ std::forward<V>(v) }
        } };
    }
    else return ret_t{ { adl_get<Is>(std::forward<T>(t))..., std::forward<V>(v) } };
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Prepends `v` to the front of `t` in a single flat pass.
 * @tparam T A `tuple_like` type.
 * @tparam V Value type to prepend (decayed/unwrapped via `std::unwrap_ref_decay_t`).
 * @param t Source tuple-like object.
 * @param v Value to insert at index `0`.
 * @return `tuple` of size `size_v<T> + 1` with `v` followed by the elements of `t`.
 */
template <tuple_like T, class V>
raze_nodiscard raze_always_inline constexpr auto push_front(T&& t, V&& v) {
    return push_front_impl(std::make_index_sequence<size_v<T>>{},
        std::forward<T>(t), std::forward<V>(v));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Appends `v` to the back of `t` in a single flat pass.
 * @tparam T A `tuple_like` type.
 * @tparam V Value type to append (decayed/unwrapped via `std::unwrap_ref_decay_t`).
 * @param t Source tuple-like object.
 * @param v Value to insert at index `size_v<T>`.
 * @return `tuple` of size `size_v<T> + 1` with the elements of `t` followed by `v`.
 */
template <tuple_like T, class V>
raze_nodiscard raze_always_inline constexpr auto push_back(T&& t, V&& v) {
    return push_back_impl(std::make_index_sequence<size_v<T>>{},
        std::forward<T>(t), std::forward<V>(v));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Removes the first element of `t` (returns `tuple<>{}` if `t` is already empty).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing elements `[1, size_v<T>)`, or `tuple<>{}`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto pop_front(T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return meta::drop<1>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Removes the last element of `t` (returns `tuple<>{}` if `t` is already empty).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing elements `[0, size_v<T> - 1)`, or `tuple<>{}`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto pop_back(T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return meta::take<size_v<T> - 1>(std::forward<T>(t));
}

template <sizetype Pos, sizetype I, tuple_like T, class V>
struct insert_elem_type {
    using type = element_t<(I < Pos) ? I : (I - 1), T>;
};

template <sizetype Pos, tuple_like T, class V>
struct insert_elem_type<Pos, Pos, T, V> {
    using type = std::unwrap_ref_decay_t<V>;
};

template <sizetype Pos, sizetype I, class T, class V>
raze_always_inline constexpr decltype(auto) insert_elem_get(T&& t, V&& v) noexcept {
    if constexpr (I < Pos) return adl_get<I>(std::forward<T>(t));
    else if constexpr (I == Pos) return std::forward<V>(v);
    else return adl_get<I - 1>(std::forward<T>(t));
}

template <sizetype Pos, class T, class V, sizetype ... Is>
raze_always_inline constexpr auto insert_at_impl(std::index_sequence<Is...>, T&& t, V&& v) {
    using ret_t = tuple<typename insert_elem_type<Pos, Is, T, V>::type...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, insert_elem_get<Pos, Is>(std::forward<T>(t), std::forward<V>(v)))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Inserts `v` at compile-time position `Pos` in a single pass with zero intermediate tuples (move-only safe).
 * @tparam Pos Insertion index (`Pos <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @tparam V Value type to insert.
 * @param t Source tuple-like object.
 * @param v Value to insert at index `Pos`.
 * @return `tuple` of size `size_v<T> + 1`.
 */
template <sizetype Pos, tuple_like T, class V>
raze_nodiscard raze_always_inline constexpr auto insert_at(T&& t, V&& v) 
    requires (Pos <= size_v<T>)
{
    returninsert_at_impl<Pos>(std::make_index_sequence<size_v<T> + 1>{},
        std::forward<T>(t), std::forward<V>(v));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `insert_at<Pos>(t, v)` accepting an `index_t<Pos>` tag.
 * @tparam Pos Insertion index (`Pos <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @tparam V Value type to insert.
 * @return `tuple` of size `size_v<T> + 1`.
 */
template <sizetype Pos, tuple_like T, class V>
    requires (Pos <= size_v<T>)
raze_nodiscard raze_always_inline constexpr auto insert_at(T&& t, index_t<Pos>, V&& v) {
    return meta::insert_at<Pos>(std::forward<T>(t), std::forward<V>(v));
}

template <sizetype Pos, class T, sizetype ... Is>
raze_always_inline constexpr auto erase_at_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<element_t<(Is < Pos) ? Is : (Is + 1), T>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<(Is < Pos) ? Is : (Is + 1)>(std::forward<T>(t)))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Erases the element at compile-time position `Pos` in a single pass with zero intermediate tuples (move-only safe).
 * @tparam Pos Index of the element to erase (`Pos < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of size `size_v<T> - 1`.
 */
template <sizetype Pos, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto erase_at(T&& t) 
    requires (Pos < size_v<T>)
{
    return erase_at_impl<Pos>(std::make_index_sequence<size_v<T> - 1>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `erase_at<Pos>(t)` accepting an `index_t<Pos>` tag.
 * @tparam Pos Index of the element to erase (`Pos < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of size `size_v<T> - 1`.
 */
template <sizetype Pos, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto erase_at(T&& t, index_t<Pos>) 
    requires (Pos < size_v<T>)
{
    return meta::erase_at<Pos>(std::forward<T>(t));
}

template <sizetype Pos, sizetype I, class T, class V>
raze_always_inline constexpr decltype(auto) replace_elem_get(T&& t, V&& v) noexcept {
    if constexpr (I == Pos) return std::forward<V>(v);
    else return adl_get<I>(std::forward<T>(t));
}

template <sizetype Pos, class T, class V, sizetype ... Is>
raze_always_inline constexpr auto replace_at_impl(std::index_sequence<Is...>, T&& t, V&& v) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        replace_elem_get<Pos, Is>(std::forward<T>(t), std::forward<V>(v)))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, replace_elem_get<Pos, Is>(std::forward<T>(t), std::forward<V>(v)))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Replaces the element at compile-time position `Pos` with `v` (allowing the element type to change).
 * @tparam Pos Replacement index (`Pos < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @tparam V Replacement value type.
 * @param t Source tuple-like object.
 * @param v Replacement value placed at index `Pos`.
 * @return `tuple` of the same size as `t` with slot `Pos` replaced by `v`.
 */
template <sizetype Pos, tuple_like T, class V>
raze_nodiscard raze_always_inline constexpr auto replace_at(T&& t, V&& v)
    requires (Pos < size_v<T>)
{
    return replace_at_impl<Pos>(std::make_index_sequence<size_v<T>>{},
        std::forward<T>(t), std::forward<V>(v));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `replace_at<Pos>(t, v)` accepting an `index_t<Pos>` tag.
 * @tparam Pos Replacement index (`Pos < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @tparam V Replacement value type.
 * @return `tuple` with slot `Pos` replaced by `v`.
 */
template <sizetype Pos, tuple_like T, class V>
raze_nodiscard raze_always_inline constexpr auto replace_at(T&& t, index_t<Pos>, V&& v)
    requires (Pos < size_v<T>)
{
    return meta::replace_at<Pos>(std::forward<T>(t), std::forward<V>(v));
}

consteval sizetype swap_index(sizetype k, sizetype i, sizetype j) noexcept {
    return (k == i) ? j : ((k == j) ? i : k);
}

template <sizetype I, sizetype J, class T, sizetype ... Is>
raze_always_inline constexpr auto swap_at_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<element_t<swap_index(Is, I, J), T>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<swap_index(Is, I, J)>(std::forward<T>(t)))
}

template <sizetype I, sizetype J, class T, sizetype ... Is>
raze_always_inline constexpr auto swap_at_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<swap_index(Is, I, J)>(std::forward<T>(t))...);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Returns a new `tuple` with the elements at compile-time indices `I` and `J` swapped.
 * @tparam I First element index (`I < size_v<T>`).
 * @tparam J Second element index (`J < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` with positions `I` and `J` exchanged.
 */
template <sizetype I, sizetype J, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto swap_at(T&& t) 
    requires (I < size_v<T>&& J < size_v<T>)
{
    return swap_at_impl<I, J>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `swap_at<I, J>(t)` accepting `index_t<I>` and `index_t<J>` tags.
 * @tparam I First element index (`I < size_v<T>`).
 * @tparam J Second element index (`J < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` with positions `I` and `J` exchanged.
 */
template <sizetype I, sizetype J, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto swap_at(T&& t, index_t<I>, index_t<J>)
    requires (I < size_v<T>&& J < size_v<T>)
{
    return meta::swap_at<I, J>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view of `t` with positions `I` and `J` exchanged.
 * @tparam I First element index (`I < size_v<T>`).
 * @tparam J Second element index (`J < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references with indices `I` and `J` swapped.
 */
template <sizetype I, sizetype J, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto swap_at_ref(T&& t) noexcept 
    requires (I < size_v<T>&& J < size_v<T>)
{
    return swap_at_ref_impl<I, J>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `swap_at_ref<I, J>(t)` accepting `index_t<I>` and `index_t<J>` tags.
 * @tparam I First element index (`I < size_v<T>`).
 * @tparam J Second element index (`J < size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of references with indices `I` and `J` swapped.
 */
template <sizetype I, sizetype J, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto swap_at_ref(T&& t, index_t<I>, index_t<J>) noexcept 
    requires (I < size_v<T>&& J < size_v<T>)
{
    return meta::swap_at_ref<I, J>(std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
