#pragma once

#include <src/raze/meta/tuple/Traits.h>


__RAZE_META_NAMESPACE_BEGIN

template <class T, sizetype ... Is>
raze_always_inline constexpr auto to_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<Is>(std::forward<T>(t))...);
}

template <sizetype N, class T, sizetype ... Is>
raze_always_inline constexpr auto reversed_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<N - 1 - Is>(std::forward<T>(t))...);
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto to_tuple_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(adl_get<Is>(std::forward<T>(t)))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Is>(std::forward<T>(t)))
}

template <class Target, class T, sizetype ... Is>
raze_always_inline constexpr Target make_from_tuple_impl(std::index_sequence<Is...>, T&& t) {
    return Target(adl_get<Is>(std::forward<T>(t))...);
}

template <class Target, class T, sizetype ... Is>
raze_always_inline constexpr Target from_tuple_impl(std::index_sequence<Is...>, T&& t) {
    return Target{ adl_get<Is>(std::forward<T>(t))... };
}

template <class F, class T, class Seq>
constexpr inline bool apply_nothrow_v = false;

template <class F, class T, sizetype ... Is>
constexpr inline bool apply_nothrow_v<F, T, std::index_sequence<Is...>> = std::is_nothrow_invocable_v<F, member_t<Is, T>...>;

template <class F, class T, sizetype ... Is>
raze_always_inline constexpr decltype(auto) apply_impl(std::index_sequence<Is...>, F&& f, T&& t)
    noexcept(std::is_nothrow_invocable_v<F, member_t<Is, T>...>)
{
    return invoke(std::forward<F>(f), adl_get<Is>(std::forward<T>(t))...);
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Creates a zero-copy forwarding-reference tuple view over all elements of `t`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references returned by `get<I>(std::forward<T>(t))`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto to_ref(T&& t) noexcept {
    return to_ref_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Creates a zero-copy forwarding-reference tuple view over the elements of `t` in reverse order.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to `t` ordered from `size_v<T> - 1` down to `0`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto reversed_ref(T&& t) noexcept {
    return reversed_ref_impl<size_v<T>>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Materializes any `tuple_like` object (`std::tuple`, `std::pair`, `std::array`, etc.) into a `raze::meta::tuple`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return A `raze::meta::tuple` containing decayed/unwrapped copies or moves of the elements of `t`.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto to_tuple(T&& t) {
    return to_tuple_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Normalizes any value to a `raze::meta::tuple`.
 *
 * - If `T` is already a `raze::meta::tuple`, forwards `x` unchanged without copying.
 * - Else if `T` satisfies `tuple_like`, converts it via `to_tuple`.
 * - Otherwise, wraps `x` in a 1-element tuple via `make_tuple(std::forward<T>(x))`.
 *
 * @tparam T Any type (tuple, tuple-like, or scalar).
 * @param x Input object.
 * @return Forwarded `raze::meta::tuple` or newly constructed `raze::meta::tuple`.
 */
template <class T>
raze_nodiscard raze_always_inline constexpr decltype(auto) as_tuple(T&& x) {
    if constexpr (is_tuple_v<T>) return std::forward<T>(x);
    else if constexpr (tuple_like<T>) return meta::to_tuple(std::forward<T>(x));
    else return meta::make_tuple(std::forward<T>(x));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Direct-initializes `Target` using the unpacked elements of `t` (`Target(get<Is>(t)...)`).
 * @tparam Target Type to construct.
 * @tparam T A `tuple_like` type.
 * @param t Tuple-like source of constructor arguments.
 * @return Constructed `Target` object.
 */
template <class Target, tuple_like T>
raze_nodiscard raze_always_inline constexpr Target make_from_tuple(T&& t) {
    return make_from_tuple_impl<Target>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Aggregate/brace-initializes `Target` using the unpacked elements of `t` (`Target{get<Is>(t)...}`).
 * @tparam Target Aggregate or brace-constructible type to initialize.
 * @tparam T A `tuple_like` type.
 * @param t Tuple-like source of initializer elements.
 * @return Constructed `Target` object.
 */
template <class Target, tuple_like T>
raze_nodiscard raze_always_inline constexpr Target from_tuple(T&& t) {
    return from_tuple_impl<Target>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Returns a reference to the first element (`index 0`) of a non-empty tuple-like object.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Forwarded reference to `get<0>(t)`.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) front(T&& t) noexcept {
    return adl_get<0>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Returns a reference to the last element (`size_v<T> - 1`) of a non-empty tuple-like object.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Forwarded reference to `get<size_v<T> - 1>(t)`.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) back(T&& t) noexcept {
    return adl_get<size_v<T> - 1>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_access
 * @brief Invokes callable `f` with the unpacked elements of `t` as arguments.
 *
 * Supports functors, lambdas, function pointers, and member pointers, propagating exact
 * `noexcept` specifications and return value categories.
 *
 * @tparam F Callable type.
 * @tparam T A `tuple_like` type.
 * @param f Callable to invoke.
 * @param t Tuple-like object supplying the arguments.
 * @return The result of invoking `f` with `get<0>(t), ..., get<N-1>(t)`.
 */
template <class F, tuple_like T>
raze_always_inline constexpr decltype(auto) apply(F&& f, T&& t)
    noexcept(apply_nothrow_v<F, T, std::make_index_sequence<size_v<T>>>)
{
    return apply_impl(std::make_index_sequence<size_v<T>>{}, std::forward<F>(f), std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END