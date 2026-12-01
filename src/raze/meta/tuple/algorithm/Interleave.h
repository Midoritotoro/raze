#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_INTERLEAVE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype S, sizetype Offset, class T, sizetype ... Is>
raze_always_inline constexpr auto stride_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<element_t<Offset + Is * S, T>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Offset + Is * S>(std::forward<T>(t)))
}

template <sizetype S, sizetype Offset, class T, sizetype ... Is>
raze_always_inline constexpr auto stride_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<Offset + Is * S>(std::forward<T>(t))...);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Selects every `S`-th element of `t` starting from `Offset`: indices `Offset, Offset + S, Offset + 2*S, ...`.
 *
 * Returns `tuple<>{}` if `Offset >= size_v<T>`.
 *
 * @tparam S Stride step (`S > 0`).
 * @tparam Offset Initial element offset (defaults to `0`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of strided elements.
 */
template <sizetype S, sizetype Offset = 0, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto stride(T&& t) 
    requires (S > 0)
{
    constexpr sizetype n = size_v<T>;
    constexpr sizetype count = (Offset < n) ? ((n - Offset + S - 1) / S) : 0;

    return stride_impl<S, Offset>(std::make_index_sequence<count>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view of every `S`-th element of `t` starting from `Offset`.
 * @tparam S Stride step (`S > 0`).
 * @tparam Offset Initial element offset (defaults to `0`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to strided elements.
 */
template <sizetype S, sizetype Offset = 0, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto stride_ref(T&& t) noexcept
    requires (S > 0)
{
    constexpr sizetype n = size_v<T>;
    constexpr sizetype count = (Offset < n) ? ((n - Offset + S - 1) / S) : 0;

    return stride_ref_impl<S, Offset>(std::make_index_sequence<count>{}, std::forward<T>(t));
}

template <sizetype K, class T0, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto interleave_impl(std::index_sequence<Is...>, T0&& t0, Ts&& ... ts) {
    using ret_t = tuple<element_t<Is / K, nth_type_t<Is % K, T0, Ts...>>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Is / K>(nth_arg<Is % K>(std::forward<T0>(t0), std::forward<Ts>(ts)...)))
}

template <sizetype K, class T0, class ... Ts, sizetype ... Is>
raze_always_inline constexpr auto interleave_ref_impl(std::index_sequence<Is...>, T0&& t0, Ts&& ... ts) noexcept {
    return meta::forward_as_tuple(adl_get<Is / K>(nth_arg<Is % K>(std::forward<T0>(t0), std::forward<Ts>(ts)...))...);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Interleaves one or more equal-size `tuple_like` objects in round-robin order (`t0[0], t1[0], ..., t0[1], t1[1], ...`).
 * @tparam T0 First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types of the same size as `T0`.
 * @param t0 First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return Flat interleaved `tuple` of size `(1 + sizeof...(Ts)) * size_v<T0>`.
 */
template <tuple_like T0, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto interleave(T0&& t0, Ts&& ... ts)
    requires (same_size_tuples<T0, Ts...>)
{
    constexpr sizetype k = 1 + sizeof...(Ts);
    constexpr sizetype m = size_v<T0>;
    constexpr sizetype total = k * m;

    return interleave_impl<k>(std::make_index_sequence<total>{}, std::forward<T0>(t0), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view interleaving `t0` and `ts...` in round-robin order.
 * @tparam T0 First `tuple_like` type.
 * @tparam Ts Additional `tuple_like` types of the same size as `T0`.
 * @param t0 First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return Flat `tuple` of interleaved element references.
 */
template <tuple_like T0, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr auto interleave_ref(T0&& t0, Ts&& ... ts) noexcept
    requires (same_size_tuples<T0, Ts...>)
{
    constexpr sizetype k = 1 + sizeof...(Ts);
    constexpr sizetype m = size_v<T0>;
    constexpr sizetype total = k * m;

    return interleave_ref_impl<k>(std::make_index_sequence<total>{}, std::forward<T0>(t0), std::forward<Ts>(ts)...);
}

template <sizetype K, class T, sizetype ... Is>
raze_always_inline constexpr auto deinterleave_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<decltype(meta::stride<K, Is>(std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::stride<K, Is>(std::forward<T>(t)))
}

template <sizetype K, class T, sizetype ... Is>
raze_always_inline constexpr auto deinterleave_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    using ret_t = tuple<decltype(meta::stride_ref<K, Is>(std::forward<T>(t)))...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, meta::stride_ref<K, Is>(std::forward<T>(t)))
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Inverse of `interleave`: separates `t` into a `K`-tuple of strided sub-tuples `(stride<K, 0>(t), ..., stride<K, K-1>(t))`.
 * @tparam K Number of interleaved channels (`K > 0`).
 * @tparam T A `tuple_like` type.
 * @param t Source interleaved tuple-like object.
 * @return `K`-element `tuple` of deinterleaved channel tuples.
 */
template <sizetype K, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto deinterleave(T&& t)
    requires (K > 0)
{
    return deinterleave_impl<K>(std::make_index_sequence<K>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `deinterleave<K>(t)` accepting an `index_t<K>` tag.
 * @tparam K Number of interleaved channels (`K > 0`).
 * @tparam T A `tuple_like` type.
 * @return `K`-element `tuple` of deinterleaved channel tuples.
 */
template <sizetype K, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto deinterleave(T&& t, index_t<K>)
    requires (K > 0)
{
    return meta::deinterleave<K>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Zero-copy reference-view inverse of `interleave`: returns a `K`-tuple of `stride_ref<K, g>(t)` views.
 * @tparam K Number of interleaved channels (`K > 0`).
 * @tparam T A `tuple_like` type.
 * @param t Source interleaved tuple-like object.
 * @return `K`-element `tuple` of deinterleaved reference-tuple views.
 */
template <sizetype K, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto deinterleave_ref(T&& t) noexcept 
    requires (K > 0)
{
    return deinterleave_ref_impl<K>(std::make_index_sequence<K>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `deinterleave_ref<K>(t)` accepting an `index_t<K>` tag.
 * @tparam K Number of interleaved channels (`K > 0`).
 * @tparam T A `tuple_like` type.
 * @return `K`-element `tuple` of deinterleaved reference-tuple views.
 */
template <sizetype K, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto deinterleave_ref(T&& t, index_t<K>) noexcept
    requires (K > 0)
{
    return meta::deinterleave_ref<K>(std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
