#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_TRANSFORM_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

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

template <class F, class T, sizetype ... Is>
raze_always_inline constexpr auto adjacent_map_impl(std::index_sequence<Is...>, F& f, T&& t) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(invoke(f, adl_get<Is>(std::forward<T>(t)), adl_get<Is + 1>(std::forward<T>(t))))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, invoke(f, adl_get<Is>(std::forward<T>(t)), adl_get<Is + 1>(std::forward<T>(t))))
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

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    return map_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto transform(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    return meta::map(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_reversed(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    constexpr sizetype n = size_v<T>;
    return map_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto transform_reversed(F&& f, T&& t, Ts&& ... ts) 
    requires (same_size_tuples<T, Ts...>)
{
    return meta::map_reversed(std::forward<F>(f), std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_index(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    return map_index_impl(std::make_index_sequence<size_v<T>>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto map_index_reversed(F&& f, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    constexpr sizetype n = size_v<T>;
    return map_index_reversed_impl<n>(std::make_index_sequence<n>{}, f,
        std::forward<T>(t), std::forward<Ts>(ts)...);
}

template <class F, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto adjacent_map(F&& f, T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n < 2) return tuple<>{};
    else return adjacent_map_impl(std::make_index_sequence<n - 1>{}, f, std::forward<T>(t));
}

template <class Target, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto member_cast(T&& t) {
    return member_cast_impl<Target>(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

template <tuple_like Mask, tuple_like A, tuple_like B>
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false)
    requires (same_size_tuples<Mask, A, B>)
{
    return meta::map(select_op{}, std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

template <tuple_like Mask, tuple_like A, tuple_like B, class BlendOp>
raze_nodiscard raze_always_inline constexpr auto select(Mask&& mask, A&& on_true, B&& on_false, BlendOp&& blend_op) 
    requires (same_size_tuples<Mask, A, B>)
{
    return meta::map(std::forward<BlendOp>(blend_op), std::forward<Mask>(mask), std::forward<A>(on_true), std::forward<B>(on_false));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
