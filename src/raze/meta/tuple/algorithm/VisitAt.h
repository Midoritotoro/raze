#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_VISITAT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <bool PassIndex, sizetype B, sizetype E, class F, class T>
raze_always_inline constexpr decltype(auto) visit_range(sizetype idx, F&& f, T&& t) {
    constexpr sizetype len = E - B;

    if constexpr (len == 1) {
        if constexpr (PassIndex) return invoke(std::forward<F>(f), index<B>, adl_get<B>(std::forward<T>(t)));
        else return invoke(std::forward<F>(f), adl_get<B>(std::forward<T>(t)));
    }
    else {
        constexpr sizetype mid = B + len / 2;

        if (idx < mid) return visit_range<PassIndex, B, mid>(idx, std::forward<F>(f), std::forward<T>(t));
        else return visit_range<PassIndex, mid, E>(idx, std::forward<F>(f), std::forward<T>(t));
    }
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Dispatches runtime index `idx` via a compile-time binary search tree to invoke `f(get<idx>(t))`.
 *
 * @warning Precondition: `idx < size_v<T>`. Out-of-bounds indices invoke `std::unreachable()` (UB).
 *          Use `try_visit_at` when bounds checking is required.
 *
 * @tparam F Visitor callable returning a common type across all element types of `T`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param idx Runtime zero-based element index (`idx < size_v<T>`).
 * @param f Visitor callable.
 * @param t Source tuple-like object.
 * @return The result of invoking `f` on the selected element.
 */
template <class F, non_empty_tuple_like T>
raze_always_inline constexpr decltype(auto) visit_at(sizetype idx, F&& f, T&& t) {
    if (idx >= size_v<T>) std::unreachable();
    return visit_range<false, 0, size_v<T>>(idx, std::forward<F>(f), std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Dispatches runtime index `idx` to invoke `f(index<I>, get<I>(t))` where `I == idx`.
 *
 * @warning Precondition: `idx < size_v<T>`. Out-of-bounds indices invoke `std::unreachable()` (UB).
 *
 * @tparam F Visitor callable accepting `(index_t<I>, member_t<I, T>)`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param idx Runtime zero-based element index (`idx < size_v<T>`).
 * @param f Visitor callable receiving both the compile-time `index<I>` tag and element reference.
 * @param t Source tuple-like object.
 * @return The result of invoking `f`.
 */
template <class F, non_empty_tuple_like T>
raze_always_inline constexpr decltype(auto) visit_at_index(sizetype idx, F&& f, T&& t) {
    if (idx >= size_v<T>) std::unreachable();
    return visit_range<true, 0, size_v<T>>(idx, std::forward<F>(f), std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_visit
 * @brief Bounds-checked runtime-index visitor that invokes `f(get<idx>(t))` if `idx < size_v<T>`.
 * @tparam F Visitor callable type.
 * @tparam T A `tuple_like` type (empty tuples are permitted and always return `false`).
 * @param idx Runtime zero-based element index.
 * @param f Visitor callable invoked when `idx` is in bounds.
 * @param t Source tuple-like object.
 * @return `true` if `idx < size_v<T>` and `f` was invoked; `false` otherwise.
 */
template <class F, tuple_like T>
raze_always_inline constexpr bool try_visit_at(sizetype idx, F&& f, T&& t) {
    if constexpr (size_v<T> == 0) return false;
    else {
        if (idx >= size_v<T>) return false;
        visit_range<false, 0, size_v<T>>(idx, std::forward<F>(f), std::forward<T>(t));
        return true;
    }
}

__RAZE_META_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
