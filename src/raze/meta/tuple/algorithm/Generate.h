#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_GENERATE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <class T, sizetype ... Is>
raze_always_inline constexpr auto fill_impl(std::index_sequence<Is...>, const T& v) {
    using elem_t = std::unwrap_ref_decay_t<const T&>;
    using ret_t = tuple<repeat_elem_t<elem_t, Is>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, (static_cast<void>(Is), v))
}

template <class F, sizetype ... Is>
raze_always_inline constexpr auto generate_impl(std::index_sequence<Is...>, F& f) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(invoke(f, index<Is>))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, invoke(f, index<Is>))
}

template <sizetype N, class F, sizetype ... Is>
raze_always_inline constexpr auto generate_reversed_impl(std::index_sequence<Is...>, F& f) {
    using ret_t = tuple<std::unwrap_ref_decay_t<decltype(invoke(f, index<N - 1 - Is>))>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, invoke(f, index<N - 1 - Is>))
}

template <class T, sizetype ... Is>
raze_always_inline constexpr auto iota_impl(std::index_sequence<Is...>, T start) {
    using ret_t = tuple<repeat_elem_t<T, Is>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, static_cast<T>(start + static_cast<T>(Is)))
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Creates a homogeneous `N`-element `tuple` with every element initialized to `v`.
 * @tparam N Number of elements to generate.
 * @tparam T Element value type.
 * @param v Value replicated into every slot.
 * @return `repeat_tuple_t<std::unwrap_ref_decay_t<const T&>, N>` filled with `v`.
 */
template <sizetype N, class T>
raze_nodiscard raze_always_inline constexpr auto fill(const T& v) {
    return fill_impl(std::make_index_sequence<N>{}, v);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Tag-dispatched overload of `fill<N>(v)` accepting an `index_t<N>` tag (e.g., `fill(4_c, 7)`).
 * @tparam N Number of elements to generate.
 * @tparam T Element value type.
 * @return `N`-element `tuple` filled with `v`.
 */
template <sizetype N, class T>
raze_nodiscard raze_always_inline constexpr auto fill(index_t<N>, const T& v) {
    return meta::fill<N>(v);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Broadcasts `v` into an `N`-element homogeneous `tuple` (alias for `fill<N>(v)`).
 * @tparam N Number of elements.
 * @tparam T Element value type.
 * @param v Value to broadcast.
 * @return `N`-element `tuple` filled with `v`.
 */
template <sizetype N, class T>
raze_nodiscard raze_always_inline constexpr auto splat(const T& v) {
    return meta::fill<N>(v);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Tag-dispatched overload of `splat<N>(v)` accepting an `index_t<N>` tag (e.g., `splat(4_c, 7)`).
 * @tparam N Number of elements.
 * @tparam T Element value type.
 * @return `N`-element `tuple` filled with `v`.
 */
template <sizetype N, class T>
raze_nodiscard raze_always_inline constexpr auto splat(index_t<N>, const T& v) {
    return meta::fill<N>(v);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Builds an `N`-element `tuple` by invoking `f(index<I>)` for `I = 0 .. N-1` in guaranteed left-to-right order.
 * @tparam N Number of elements to generate.
 * @tparam F Generator callable accepting `index_t<I>`.
 * @param f Generator callable.
 * @return `tuple` containing `(f(index<0>), ..., f(index<N-1>))`.
 */
template <sizetype N, class F>
raze_nodiscard raze_always_inline constexpr auto generate(F&& f) {
    return generate_impl(std::make_index_sequence<N>{}, f);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Tag-dispatched overload of `generate<N>(f)` accepting an `index_t<N>` tag.
 * @tparam N Number of elements to generate.
 * @tparam F Generator callable accepting `index_t<I>`.
 * @return `tuple` containing `(f(index<0>), ..., f(index<N-1>))`.
 */
template <sizetype N, class F>
raze_nodiscard raze_always_inline constexpr auto generate(index_t<N>, F&& f) {
    return meta::generate<N>(std::forward<F>(f));
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Builds an `N`-element `tuple` by invoking `f(index<N - 1 - I>)` for `I = 0 .. N-1`.
 * @tparam N Number of elements to generate.
 * @tparam F Generator callable accepting `index_t<R>`.
 * @param f Generator callable.
 * @return `tuple` containing `(f(index<N-1>), ..., f(index<0>))`.
 */
template <sizetype N, class F>
raze_nodiscard raze_always_inline constexpr auto generate_reversed(F&& f) {
    return generate_reversed_impl<N>(std::make_index_sequence<N>{}, f);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Tag-dispatched overload of `generate_reversed<N>(f)` accepting an `index_t<N>` tag.
 * @tparam N Number of elements to generate.
 * @tparam F Generator callable accepting `index_t<R>`.
 * @return `tuple` containing `(f(index<N-1>), ..., f(index<0>))`.
 */
template <sizetype N, class F>
raze_nodiscard raze_always_inline constexpr auto generate_reversed(index_t<N>, F&& f) {
    return meta::generate_reversed<N>(std::forward<F>(f));
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Builds an `N`-element homogeneous `tuple<T, ..., T>` containing sequentially increasing values `start, start + 1, ..., start + N - 1`.
 * @tparam N Number of elements.
 * @tparam T Arithmetic element type (defaults to `sizetype`).
 * @param start Starting value (defaults to `T{0}`).
 * @return Homogeneous `tuple` of ascending values.
 */
template <sizetype N, class T = sizetype>
raze_nodiscard raze_always_inline constexpr auto iota(T start = T{ 0 }) {
    return iota_impl(std::make_index_sequence<N>{}, start);
}

/**
 * @ingroup raze_meta_tuple_generate
 * @brief Tag-dispatched overload of `iota<N, T>(start)` accepting an `index_t<N>` tag (e.g., `iota(4_c, 10)`).
 * @tparam N Number of elements.
 * @tparam T Arithmetic element type (defaults to `sizetype`).
 * @return Homogeneous `tuple` of ascending values starting at `start`.
 */
template <sizetype N, class T = sizetype>
raze_nodiscard raze_always_inline constexpr auto iota(index_t<N>, T start = T{ 0 }) {
    return meta::iota<N, T>(start);
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
