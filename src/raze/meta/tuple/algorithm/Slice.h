#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_SLICE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <sizetype Begin, class T, sizetype ... Is>
raze_always_inline constexpr auto slice_impl(std::index_sequence<Is...>, T&& t) {
    using ret_t = tuple<element_t<Begin + Is, T>...>;
    __RAZE_RETURN_TUPLE_BRACED(ret_t, adl_get<Begin + Is>(std::forward<T>(t)))
}

template <sizetype Begin, class T, sizetype ... Is>
raze_always_inline constexpr auto slice_ref_impl(std::index_sequence<Is...>, T&& t) noexcept {
    return meta::forward_as_tuple(adl_get<Begin + Is>(std::forward<T>(t))...);
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Extracts the half-open sub-tuple `[Begin, End)` from `t`.
 * @tparam Begin Inclusive start index (`Begin <= End`).
 * @tparam End Exclusive end index (`End <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` containing elements `Begin .. End - 1`.
 */
template <sizetype Begin, sizetype End, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto slice(T&& t)
    requires (Begin <= End && End <= size_v<T>)
{
    return slice_impl<Begin>(std::make_index_sequence<End - Begin>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view of the half-open range `[Begin, End)` in `t`.
 * @tparam Begin Inclusive start index (`Begin <= End`).
 * @tparam End Exclusive end index (`End <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to elements `Begin .. End - 1`.
 */
template <sizetype Begin, sizetype End, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto slice_ref(T&& t) noexcept
    requires (Begin <= End && End <= size_v<T>)
{
    return slice_ref_impl<Begin>(std::make_index_sequence<End - Begin>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched sub-tuple extraction over `[Begin, End)` (e.g., `extract(t, 1_c, 4_c)`).
 * @tparam Begin Inclusive start index (`Begin <= End`).
 * @tparam End Exclusive end index (`End <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` containing elements `Begin .. End - 1`.
 */
template <sizetype Begin, sizetype End, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto extract(T&& t, index_t<Begin>, index_t<End>)
    requires (Begin <= End && End <= size_v<T>)
{
    return meta::slice<Begin, End>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched suffix extraction over `[Begin, size_v<T>)` (e.g., `extract(t, 2_c)`).
 * @tparam Begin Inclusive start index (`Begin <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` containing elements `Begin .. size_v<T> - 1`.
 */
template <sizetype Begin, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto extract(T&& t, index_t<Begin>)
    requires (Begin <= size_v<T>)
{
    return meta::slice<Begin, size_v<T>>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched zero-copy reference view over `[Begin, End)` (e.g., `extract_ref(t, 1_c, 4_c)`).
 * @tparam Begin Inclusive start index (`Begin <= End`).
 * @tparam End Exclusive end index (`End <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of references to elements `Begin .. End - 1`.
 */
template <sizetype Begin, sizetype End, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto extract_ref(T&& t, index_t<Begin>, index_t<End>) noexcept
    requires (Begin <= End && End <= size_v<T>)
{
    return meta::slice_ref<Begin, End>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched zero-copy reference view over `[Begin, size_v<T>)` (e.g., `extract_ref(t, 2_c)`).
 * @tparam Begin Inclusive start index (`Begin <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of references to elements `Begin .. size_v<T> - 1`.
 */
template <sizetype Begin, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto extract_ref(T&& t, index_t<Begin>) noexcept
    requires (Begin <= size_v<T>)
{
    return meta::slice_ref<Begin, size_v<T>>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Returns a `tuple` containing the first `N` elements of `t`.
 * @tparam N Number of leading elements to take (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of elements `[0, N)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto take(T&& t)
    requires (N <= size_v<T>)
{
    return meta::slice<0, N>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `take<N>(t)` accepting an `index_t<N>` tag.
 * @tparam N Number of leading elements to take (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of elements `[0, N)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto take(T&& t, index_t<N>)
    requires (N <= size_v<T>)
{
    return meta::slice<0, N>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view of the first `N` elements of `t`.
 * @tparam N Number of leading elements (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to elements `[0, N)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto take_ref(T&& t) noexcept
    requires (N <= size_v<T>)
{
    return meta::slice_ref<0, N>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `take_ref<N>(t)` accepting an `index_t<N>` tag.
 * @tparam N Number of leading elements (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of references to elements `[0, N)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto take_ref(T&& t, index_t<N>) noexcept
    requires (N <= size_v<T>)
{
    return meta::slice_ref<0, N>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Returns a `tuple` with the first `N` elements of `t` removed (`[N, size_v<T>)`).
 * @tparam N Number of leading elements to drop (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of elements `[N, size_v<T>)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto drop(T&& t)
    requires (N <= size_v<T>)
{
    return meta::slice<N, size_v<T>>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `drop<N>(t)` accepting an `index_t<N>` tag.
 * @tparam N Number of leading elements to drop (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of elements `[N, size_v<T>)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto drop(T&& t, index_t<N>)
    requires (N <= size_v<T>)
{
    return meta::slice<N, size_v<T>>(std::forward<T>(t));

}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Creates a zero-copy forwarding-reference view skipping the first `N` elements of `t`.
 * @tparam N Number of leading elements to skip (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return `tuple` of references to elements `[N, size_v<T>)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto drop_ref(T&& t) noexcept
    requires (N <= size_v<T>)
{
    return meta::slice_ref<N, size_v<T>>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `drop_ref<N>(t)` accepting an `index_t<N>` tag.
 * @tparam N Number of leading elements to skip (`N <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return `tuple` of references to elements `[N, size_v<T>)`.
 */
template <sizetype N, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto drop_ref(T&& t, index_t<N>) noexcept
    requires (N <= size_v<T>)
{
    return meta::slice_ref<N, size_v<T>>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Splits `t` at index `At` into a 2-tuple `(slice<0, At>(t), slice<At, N>(t))`.
 * @tparam At Split position (`At <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return 2-element `tuple` containing the prefix and suffix sub-tuples.
 */
template <sizetype At, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split(T&& t)
    requires (At <= size_v<T>)
{
    return meta::make_tuple(meta::slice<0, At>(std::forward<T>(t)),
        meta::slice<At, size_v<T>>(std::forward<T>(t)));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `split<At>(t)` accepting an `index_t<At>` tag.
 * @tparam At Split position (`At <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return 2-element `tuple` containing the prefix and suffix sub-tuples.
 */
template <sizetype At, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split(T&& t, index_t<At>)
    requires (At <= size_v<T>)
{
    return meta::split<At>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Splits `t` at index `At` into a 2-tuple of zero-copy reference views `(slice_ref<0, At>(t), slice_ref<At, N>(t))`.
 * @tparam At Split position (`At <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return 2-element `tuple` of reference-tuple views.
 */
template <sizetype At, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split_ref(T&& t) noexcept
    requires (At <= size_v<T>)
{
    return meta::make_tuple(meta::slice_ref<0, At>(std::forward<T>(t)),
        meta::slice_ref<At, size_v<T>>(std::forward<T>(t)));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Tag-dispatched overload of `split_ref<At>(t)` accepting an `index_t<At>` tag.
 * @tparam At Split position (`At <= size_v<T>`).
 * @tparam T A `tuple_like` type.
 * @return 2-element `tuple` of reference-tuple views.
 */
template <sizetype At, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split_ref(T&& t, index_t<At>) noexcept
    requires (At <= size_v<T>)
{
    return meta::split_ref<At>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Splits an even-sized `tuple_like` object into two equal halves `(lo, hi)`.
 * @tparam T A `tuple_like` type with `size_v<T> % 2 == 0`.
 * @param t Source tuple-like object.
 * @return 2-element `tuple` of the lower and upper halves.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split_half(T&& t)
    requires (size_v<T> % 2 == 0)
{
    return meta::split<size_v<T> / 2>(std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_structural
 * @brief Splits an even-sized `tuple_like` object into two equal-size zero-copy reference views `(lo_ref, hi_ref)`.
 * @tparam T A `tuple_like` type with `size_v<T> % 2 == 0`.
 * @param t Source tuple-like object.
 * @return 2-element `tuple` of reference views for the lower and upper halves.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr auto split_half_ref(T&& t) noexcept
    requires (size_v<T> % 2 == 0)
{
    return meta::split_ref<size_v<T> / 2>(std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
