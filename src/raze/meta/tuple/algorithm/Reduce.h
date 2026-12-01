#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#    define RAZE_P10_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#    define RAZE_P20_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#    define RAZE_P30_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#    define RAZE_P40_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#    define RAZE_P50_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_)
#  define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Fold.h>

__RAZE_META_NAMESPACE_BEGIN

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Reduces a non-empty `tuple_like` via a balanced binary tree to minimize dependency chain depth (ILP-friendly).
 * @tparam Op Associative binary reduction operator.
 * @tparam T A `non_empty_tuple_like` type.
 * @param op Binary reduction operator.
 * @param t Source tuple-like object.
 * @return Reduced value.
 */
template <class Op, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) reduce(Op&& op, T&& t) {
    return tree_reduce<0, size_v<T>>(op, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Reduces `t` via a balanced binary tree and combines the result with `init` via `op(init, tree_result)`.
 * @tparam Op Associative binary reduction operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial value type.
 * @param op Binary reduction operator.
 * @param t Source tuple-like object.
 * @param init Initial value (returned directly if `size_v<T> == 0`).
 * @return Reduced value.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto reduce(Op&& op, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return invoke(op, std::forward<Init>(init), tree_reduce<0, size_v<T>>(op, std::forward<T>(t)));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Fused transform and balanced binary-tree reduction across one or more equal-size non-empty tuples without intermediate tuple materialization.
 * @tparam F Element-wise transform callable.
 * @tparam Op Associative binary reduction operator.
 * @tparam T First `non_empty_tuple_like` type.
 * @tparam Ts Additional `tuple_like` types of the same size as `T`.
 * @param f Transform callable invoked on corresponding elements.
 * @param op Binary reduction operator combining transformed results.
 * @param t First source tuple-like object.
 * @param ts Additional source tuple-like objects.
 * @return Reduced value.
 */
template <class F, class Op, non_empty_tuple_like T, tuple_like ... Ts>
raze_nodiscard raze_always_inline constexpr decltype(auto) map_reduce(F&& f, Op&& op, T&& t, Ts&& ... ts)
    requires (same_size_tuples<T, Ts...>)
{
    return tree_map_reduce<0, size_v<T>>(f, op, std::forward<T>(t), std::forward<Ts>(ts)...);
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree sum (`+`) of all elements in a non-empty tuple-like object.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Sum of elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto sum(T&& t) {
    return meta::reduce(plus_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree sum (`+`) of `init` and all elements in `t`.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial value type.
 * @param t Source tuple-like object.
 * @param init Initial additive value.
 * @return Sum of `init` and all elements of `t`.
 */
template <tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto sum(T&& t, Init&& init) {
    return meta::reduce(plus_op{}, std::forward<T>(t), std::forward<Init>(init));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree product (`*`) of all elements in a non-empty tuple-like object.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Product of elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto prod(T&& t) {
    return meta::reduce(multiplies_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree product (`*`) of `init` and all elements in `t`.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial value type.
 * @param t Source tuple-like object.
 * @param init Initial multiplicative value.
 * @return Product of `init` and all elements of `t`.
 */
template <tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto prod(T&& t, Init&& init) {
    return meta::reduce(multiplies_op{}, std::forward<T>(t), std::forward<Init>(init));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree bitwise AND (`&`) of all elements in `t`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Bitwise AND reduction of all elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto bit_and(T&& t) {
    return meta::reduce(bit_and_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree bitwise OR (`|`) of all elements in `t`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Bitwise OR reduction of all elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto bit_or(T&& t) {
    return meta::reduce(bit_or_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the balanced tree bitwise XOR (`^`) of all elements in `t`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Bitwise XOR reduction of all elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto bit_xor(T&& t) {
    return meta::reduce(bit_xor_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Returns the minimum element of a non-empty tuple-like object using `<`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Minimum value across all elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto min(T&& t) {
    return meta::reduce(min_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Returns the minimum projected value `proj(elem)` across all elements of `t`.
 * @tparam T A `non_empty_tuple_like` type.
 * @tparam Proj Unary projection callable.
 * @param t Source tuple-like object.
 * @param proj Projection applied to each element before comparing with `<`.
 * @return Minimum projected value.
 */
template <non_empty_tuple_like T, class Proj>
raze_nodiscard raze_always_inline constexpr auto min(T&& t, Proj&& proj) {
    return meta::map_reduce(std::forward<Proj>(proj), min_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Returns the maximum element of a non-empty tuple-like object using `<`.
 * @tparam T A `non_empty_tuple_like` type.
 * @param t Source tuple-like object.
 * @return Maximum value across all elements.
 */
template <non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr auto max(T&& t) {
    return meta::reduce(max_op{}, std::forward<T>(t));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Returns the maximum projected value `proj(elem)` across all elements of `t`.
 * @tparam T A `non_empty_tuple_like` type.
 * @tparam Proj Unary projection callable.
 * @param t Source tuple-like object.
 * @param proj Projection applied to each element before comparing with `<`.
 * @return Maximum projected value.
 */
template <non_empty_tuple_like T, class Proj>
raze_nodiscard raze_always_inline constexpr auto max(T&& t, Proj&& proj) {
    return meta::map_reduce(std::forward<Proj>(proj), max_op{}, std::forward<T>(t));
}

__RAZE_META_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
