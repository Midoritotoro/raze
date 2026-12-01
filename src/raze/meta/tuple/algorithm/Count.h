#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_COUNT_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>

__RAZE_META_NAMESPACE_BEGIN

template <class Value>
struct equal_to_val_pred {
    const Value& _v;

    template <class Elem>
    raze_always_inline constexpr bool operator()(const Elem& elem) const {
        if constexpr (requires { { elem == _v } -> std::convertible_to<bool>; }) return static_cast<bool>(elem == _v);
        else return false;
    }
};

template <class T, class Pred, sizetype ... Is>
raze_always_inline constexpr sizetype count_if_impl(std::index_sequence<Is...>, T&& t, Pred& pred) {
    return ((static_cast<bool>(invoke(pred, adl_get<Is>(std::forward<T>(t))))
        ? sizetype{ 1 } : sizetype{ 0 }) + ... + sizetype{ 0 });
}

template <class T, sizetype ... Is>
raze_always_inline constexpr sizetype count_truthy_impl(std::index_sequence<Is...>, T&& t) {
    return ((static_cast<bool>(adl_get<Is>(std::forward<T>(t)))
        ? sizetype{ 1 } : sizetype{ 0 }) + ... + sizetype{ 0 });
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` satisfy unary predicate `pred`.
 * @tparam T A `tuple_like` type.
 * @tparam Pred Unary predicate callable.
 * @param t Source tuple-like object.
 * @param pred Predicate applied to each element.
 * @return Number of matching elements.
 */
template <tuple_like T, class Pred>
raze_nodiscard raze_always_inline constexpr sizetype count_if(T&& t, Pred&& pred) {
    return count_if_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t), pred);
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` are contextually convertible to `true`.
 * @tparam T A `tuple_like` type.
 * @param t Source tuple-like object.
 * @return Number of truthy elements.
 */
template <tuple_like T>
raze_nodiscard raze_always_inline constexpr sizetype count(T&& t) {
    return count_truthy_impl(std::make_index_sequence<size_v<T>>{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_query
 * @brief Counts how many elements of `t` compare equal to `v`.
 *
 * Heterogeneous elements whose type is not equality-comparable with `Value` safely evaluate to `false`
 * rather than failing to compile.
 *
 * @tparam T A `tuple_like` type.
 * @tparam Value Target value type.
 * @param t Source tuple-like object.
 * @param v Value to compare elements against.
 * @return Number of elements comparing equal to `v`.
 */
template <tuple_like T, class Value>
raze_nodiscard raze_always_inline constexpr sizetype count(T&& t, const Value& v) {
    return meta::count_if(std::forward<T>(t), equal_to_val_pred<Value>{ v });
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
