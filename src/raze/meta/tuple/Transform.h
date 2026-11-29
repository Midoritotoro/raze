#pragma once

#include <src/raze/meta/tuple/Traits.h>


__RAZE_META_NAMESPACE_BEGIN

template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr decltype(auto) __map_step(F& f, T&& t, Ts&& ... ts) {
    return __invoke(
        f, __adl_get<I>(std::forward<T>(t)), __adl_get<I>(std::forward<Ts>(ts))...);
}

template <sizetype I, class F, class T, class ... Ts>
raze_always_inline constexpr decltype(auto) __map_index_step(F& f, T&& t, Ts&& ... ts) {
    return __invoke(
        f, index<I>, __adl_get<I>(std::forward<T>(t)), __adl_get<I>(std::forward<Ts>(ts))...);
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto __map_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        __map_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        __map_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto __map_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        __map_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        __map_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto __map_index_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        __map_index_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        __map_index_step<Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <sizetype N, class F, class T, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto __map_index_reversed_impl(std::index_sequence<Is...>, F& f, T&& t, Ts&& ... ts) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        __map_index_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        __map_index_step<N - 1 - Is>(f, std::forward<T>(t), std::forward<Ts>(ts)...))
}

template <class F, class T, sizetype ... Is>
raze_always_inline constexpr auto __adjacent_map_impl(std::index_sequence<Is...>, F& f, T&& t) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(
        __invoke(f, __adl_get<Is>(std::forward<T>(t)), __adl_get<Is + 1>(std::forward<T>(t))))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t,
        __invoke(f, __adl_get<Is>(std::forward<T>(t)), __adl_get<Is + 1>(std::forward<T>(t))))
}

template <class Target, class T, sizetype ... Is>
raze_always_inline constexpr auto __member_cast_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<__repeat_elem_t<Target, Is>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, static_cast<Target>(__adl_get<Is>(std::forward<T>(t))))
}

struct __select_op {
    template <class M, class A, class B>
    raze_always_inline constexpr auto operator()(M&& m, A&& a, B&& b) const {
        return static_cast<bool>(m)
            ? std::forward<A>(a)
            : std::forward<B>(b);
    }
};

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto map(F&& f, T&& t, Ts&& ... ts) {
    return __map_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto transform(F&& f, T&& t, Ts&& ... ts) {
    return meta::map(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto map_reversed(F&& f, T&& t, Ts&& ... ts) {
    constexpr sizetype n = size_v<T>;
    return __map_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto transform_reversed(F&& f, T&& t, Ts&& ... ts) {
    return meta::map_reversed(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto map_index(F&& f, T&& t, Ts&& ... ts) {
    return __map_index_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
    requires (same_size_tuples<T, Ts...>)
raze_nodiscard raze_always_inline constexpr auto map_index_reversed(F&& f, T&& t, Ts&& ... ts) {
    constexpr sizetype n = size_v<T>;
    return __map_index_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto adjacent_map(F&& f, T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n < 2)
        return tuple<>{};
    else
        return __adjacent_map_impl(std::make_index_sequence<n - 1>{}, f, std::forward<T>(t));
}

template <class Target, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto member_cast(T&& t) {
    return __member_cast_impl<Target>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

template <tuple_like Mask, tuple_like A, tuple_like B>
    requires (same_size_tuples<Mask, A, B>)
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false) {
    return meta::map(__select_op{},
        std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

template <tuple_like Mask, tuple_like A, tuple_like B, class BlendOp>
    requires (same_size_tuples<Mask, A, B>)
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false, BlendOp&& blend_op) {
    return meta::map(std::forward<BlendOp>(blend_op),
        std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

__RAZE_META_NAMESPACE_END
