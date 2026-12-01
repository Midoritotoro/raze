#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_STORAGE_APPLY_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/storage/View.h>


__RAZE_META_NAMESPACE_BEGIN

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
#else
#  undef __RAZE_HDR_ENTER__
#endif
