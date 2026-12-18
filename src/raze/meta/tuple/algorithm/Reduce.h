#ifndef RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_
#define RAZE_GUARD_SRC_RAZE_META_TUPLE_ALGORITHM_REDUCE_H_
#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/algorithm/Fold.h>

__RAZE_META_NAMESPACE_BEGIN

/**
 * @ingroup raze_meta_tuple_reduce
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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
 * @razeheader{raze/meta/Meta.h}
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

/**
 * @ingroup raze_meta_tuple_reduce
 * @razeheader{raze/meta/Meta.h}
 * @brief Generalized inner product combining `prod_op(t1[i], t2[i])` via a balanced tree using `sum_op` and initial value `init`.
 * @tparam T1 First `tuple_like` type.
 * @tparam T2 Second `tuple_like` type (`size_v<T1> == size_v<T2>`).
 * @tparam Init Initial accumulator type.
 * @tparam SumOp Binary reduction operator.
 * @tparam ProdOp Binary element-combining operator.
 * @param t1 First tuple-like operand.
 * @param t2 Second tuple-like operand.
 * @param init Initial value.
 * @param sum_op Reduction operator.
 * @param prod_op Pairwise combination operator.
 * @return Generalized inner product result.
 */
template <tuple_like T1, tuple_like T2, class Init, class SumOp, class ProdOp>
raze_nodiscard raze_always_inline constexpr auto inner_product(T1&& t1, T2&& t2, Init&& init, SumOp&& sum_op, ProdOp&& prod_op)
    requires (size_v<T1> == size_v<T2>)
{
    if constexpr (size_v<T1> == 0) return std::forward<Init>(init);
    else return invoke(sum_op, std::forward<Init>(init),
        meta::map_reduce(prod_op, sum_op, std::forward<T1>(t1), std::forward<T2>(t2)));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @razeheader{raze/meta/Meta.h}
 * @brief Computes the standard dot product `init + sum_i(t1[i] * t2[i])` using balanced tree reduction.
 * @tparam T1 First `tuple_like` type.
 * @tparam T2 Second `tuple_like` type (`size_v<T1> == size_v<T2>`).
 * @tparam Init Initial accumulator type.
 * @param t1 First tuple-like operand.
 * @param t2 Second tuple-like operand.
 * @param init Initial additive value.
 * @return Inner product result.
 */
template <tuple_like T1, tuple_like T2, class Init>
raze_nodiscard raze_always_inline constexpr auto inner_product(T1&& t1, T2&& t2, Init&& init)
    requires (size_v<T1> == size_v<T2>)
{
    return meta::inner_product(std::forward<T1>(t1), std::forward<T2>(t2), std::forward<Init>(init), plus_op{}, multiplies_op{});
}

__RAZE_META_NAMESPACE_END
#endif
