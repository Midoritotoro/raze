#ifndef RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_
#define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_
#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

/// @cond
template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr decltype(auto) map_step(F& f, T&& t, Ts&& ... ts) {
    return invoke(f, adl_get<I>(std::forward<T>(t)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr decltype(auto) map_index_step(F& f, T&& t, Ts&& ... ts) {
    return invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), adl_get<I>(std::forward<Ts>(ts))...);
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto map_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(map_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, map_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto map_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(map_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, map_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto map_index_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(map_index_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, map_index_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto map_index_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(map_index_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, map_index_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <sizetype I, sizetype N, class F, class T>
raze_always_inline constexpr decltype(auto) adjacent_map_step(F& f, T&& t) {
    if constexpr (I == 0 && I + 1 == N - 1)
        return invoke(f, adl_get<I>(std::forward<T>(t)), adl_get<I + 1>(std::forward<T>(t)));
    else if constexpr (I == 0)
        return invoke(f, adl_get<I>(std::forward<T>(t)), adl_get<I + 1>(t));
    else if constexpr (I + 1 == N - 1)
        return invoke(f, adl_get<I>(t), adl_get<I + 1>(std::forward<T>(t)));
    else
        return invoke(f, adl_get<I>(t), adl_get<I + 1>(t));
}

template <class F, class T, sizetype ... Is>
raze_always_inline constexpr auto adjacent_map_impl(std::index_sequence<Is...>, F& f, T&& t) {
    constexpr sizetype N = sizeof...(Is) + 1;
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(adjacent_map_step<Is, N>(f, std::forward<T>(t)))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adjacent_map_step<Is, N>(f, std::forward<T>(t)))
}

template <class Target, class T, sizetype ... Is>
raze_always_inline constexpr auto member_cast_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<repeat_elem_t<Target, Is>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, static_cast<Target>(adl_get<Is>(std::forward<T>(t))))
}

struct select_op {
    template <class M, class A, class B>
    raze_always_inline constexpr auto operator()(M&& m, A&& a, B&& b) const {
        return static_cast<bool>(m) ? std::forward<A>(a) : std::forward<B>(b);
    }
};
/// @endcond

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Applies `f` element-wise across one or more equal-size `tuple_like` objects.
 *
 * Returns a `raze::meta::tuple` holding the decayed, `std::reference_wrapper`-unwrapped
 * result of `f(get<I>(t), get<I>(ts)...)` for each index `I` in `[0, size_v<T>)`.
 *
 * @tparam F Element-wise callable.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    return map_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Alias for `raze::meta::map`: applies `f` element-wise across equal-size `tuple_like` objects.
 * @tparam F Element-wise callable.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto transform(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    return meta::map(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Applies `f` element-wise in reverse index order (`size_v<T> - 1` down to `0`).
 * @tparam F Element-wise callable.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index in descending order.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results in reversed order.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_reversed(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    constexpr sizetype n = size_v<T>;
    return map_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Alias for `raze::meta::map_reversed`: applies `f` element-wise in reverse index order.
 * @tparam F Element-wise callable.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index in descending order.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results in reversed order.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto transform_reversed(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    return meta::map_reversed(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Applies `f(index<I>, get<I>(t), get<I>(ts)...)` across equal-size `tuple_like` objects.
 * @tparam F Indexed callable accepting `(index_t<I>, elems...)`.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index with compile-time `index<I>` tag.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_index(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    return map_index_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Applies `f(index<I>, get<I>(t), get<I>(ts)...)` in reverse index order (`size_v<T> - 1` down to `0`).
 * @tparam F Indexed callable accepting `(index_t<I>, elems...)`.
 * @tparam T First `tuple_like` object.
 * @tparam Ts Additional `tuple_like` objects matching `size_v<T>`.
 * @param f Callable invoked once per index in descending order with compile-time `index<I>` tag.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return `tuple` of transformed results in reversed order.
 */
template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_index_reversed(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    constexpr sizetype n = size_v<T>;
    return map_index_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Applies `f` to each consecutive pair `(get<I>(t), get<I + 1>(t))`.
 * @tparam F Binary callable invoked on adjacent elements.
 * @tparam T A `tuple_like` object.
 * @param f Binary callable.
 * @param t Source tuple-like object.
 * @return `tuple` of length `size_v<T> - 1`, or `tuple<>` when `size_v<T> < 2`.
 */
template <class F, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto adjacent_map(F&& f, T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n < 2) return tuple<>{};
    else return adjacent_map_impl(std::make_index_sequence<n - 1>{}, f, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Converts every element of `t` to `Target` via `static_cast<Target>`.
 * @tparam Target Destination scalar/element type.
 * @tparam T A `tuple_like` object.
 * @param t Source tuple-like object.
 * @return Homogeneous `tuple` of `size_v<T>` elements of type `Target`.
 */
template <class Target, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto member_cast(T&& t) {
    return member_cast_impl<Target>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Selects lane-by-lane between `on_true` and `on_false` using boolean mask tuple `mask`.
 * @tparam Mask Tuple-like sequence of mask values convertible to `bool`.
 * @tparam A Tuple-like sequence selected where mask is truthy.
 * @tparam B Tuple-like sequence selected where mask is falsy.
 * @param mask Condition tuple.
 * @param on_true Values chosen when the corresponding mask element is true.
 * @param on_false Values chosen when the corresponding mask element is false.
 * @return `tuple` containing the selected element at each index.
 */
template <tuple_like Mask, tuple_like A, tuple_like B>
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false)
    requires (same_size_tuples<Mask, A, B>)
{
    return meta::map(select_op{}, std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

/**
 * @ingroup raze_meta_tuple_transform
 * @razeheader{raze/meta/Meta.h}
 * @brief Selects lane-by-lane between `on_true` and `on_false` using a custom ternary `blend_op(m, a, b)`.
 * @tparam Mask Tuple-like mask/predicate sequence.
 * @tparam A First candidate tuple-like sequence.
 * @tparam B Second candidate tuple-like sequence.
 * @tparam BlendOp Ternary blend callable invoked as `blend_op(get<I>(mask), get<I>(on_true), get<I>(on_false))`.
 * @param mask Condition tuple.
 * @param on_true First candidate tuple.
 * @param on_false Second candidate tuple.
 * @param blend_op Custom blend callable (e.g., `raze::vx::select`).
 * @return `tuple` of blended results.
 */
template <tuple_like Mask, tuple_like A, tuple_like B, class BlendOp>
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false, BlendOp&& blend_op) 
    requires (same_size_tuples<Mask, A, B>)
{
    return meta::map(std::forward<BlendOp>(blend_op), std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

__RAZE_META_NAMESPACE_END
#endif
