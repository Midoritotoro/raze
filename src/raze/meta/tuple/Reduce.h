#pragma once

#include <src/raze/meta/tuple/Traits.h>


__RAZE_META_NAMESPACE_BEGIN

template <sizetype I, sizetype N, class F, class T, class Acc>
raze_always_inline constexpr decltype(auto) fold_left_impl(F& f, T&& t, Acc&& acc) {
    if constexpr (I + 1 == N) return invoke(f, std::forward<Acc>(acc), adl_get<I>(std::forward<T>(t)));
    else {
        decltype(auto) next = invoke(f, std::forward<Acc>(acc), adl_get<I>(std::forward<T>(t)));
        return fold_left_impl<I + 1, N>(f, std::forward<T>(t), std::forward<decltype(next)>(next));
    }
}

template <sizetype I, sizetype N, class F, class T, class Acc>
raze_always_inline constexpr decltype(auto) fold_left_index_impl(F& f, T&& t, Acc&& acc) {
    if constexpr (I + 1 == N) return invoke(f, std::forward<Acc>(acc), index<I>, adl_get<I>(std::forward<T>(t)));
    else {
        decltype(auto) next = invoke(f, std::forward<Acc>(acc), index<I>, adl_get<I>(std::forward<T>(t)));
        return fold_left_index_impl<I + 1, N>(f, std::forward<T>(t), std::forward<decltype(next)>(next));
    }
}

template <sizetype I, sizetype N, class F, class T, class Init>
raze_always_inline constexpr decltype(auto) fold_right_impl(F& f, T&& t, Init&& init) {
    if constexpr (I + 1 == N) return invoke(f, adl_get<I>(std::forward<T>(t)), std::forward<Init>(init));
    else {
        decltype(auto) tail = fold_right_impl<I + 1, N>(f, std::forward<T>(t), std::forward<Init>(init));
        return invoke(f, adl_get<I>(std::forward<T>(t)), std::forward<decltype(tail)>(tail));
    }
}

template <sizetype I, sizetype N, class F, class T, class Init>
raze_always_inline constexpr decltype(auto) fold_right_index_impl(F& f, T&& t, Init&& init) {
    if constexpr (I + 1 == N) return invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), std::forward<Init>(init));
    else {
        decltype(auto) tail = fold_right_index_impl<I + 1, N>(f, std::forward<T>(t), std::forward<Init>(init));
        return invoke(f, index<I>, adl_get<I>(std::forward<T>(t)), std::forward<decltype(tail)>(tail));
    }
}

template <sizetype B, sizetype E, class Op, class T>
raze_always_inline constexpr decltype(auto) tree_reduce(Op& op, T&& t) {
    constexpr sizetype len = E - B;

    if constexpr (len == 1) return adl_get<B>(std::forward<T>(t));
    else if constexpr (len == 2) return invoke(op, adl_get<B>(std::forward<T>(t)), adl_get<B + 1>(std::forward<T>(t)));
    else {
        constexpr sizetype mid = B + len / 2;
        return invoke(op, tree_reduce<B, mid>(op, std::forward<T>(t)),
            tree_reduce<mid, E>(op, std::forward<T>(t)));
    }
}

template <sizetype B, sizetype E, class F, class Op, class ... Ts>
raze_always_inline constexpr decltype(auto) tree_map_reduce(F& f, Op& op, Ts&& ... ts) {
    constexpr sizetype len = E - B;

    if constexpr (len == 1) return invoke(f, adl_get<B>(std::forward<Ts>(ts))...);
    else if constexpr (len == 2) {
        return invoke(op, invoke(f, adl_get<B>(std::forward<Ts>(ts))...),
            invoke(f, adl_get<B + 1>(std::forward<Ts>(ts))...));
    }
    else {
        constexpr sizetype mid = B + len / 2;
        return invoke(op, tree_map_reduce<B, mid>(f, op, std::forward<Ts>(ts)...),
            tree_map_reduce<mid, E>(f, op, std::forward<Ts>(ts)...));
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto inc_scan_l(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == size_v<T>) return meta::make_tuple(std::move(acc)..., std::move(cur));
    else {
        auto next = invoke(op, cur, adl_get<I>(std::forward<T>(t)));
        return inc_scan_l<I + 1>(op, std::forward<T>(t), std::move(next),
            std::move(acc)..., std::move(cur));
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto exc_scan_l(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I + 1 == size_v<T>) return meta::make_tuple(std::move(acc)..., std::move(cur));
    else {
        auto next = invoke(op, cur, __adl_get<I>(std::forward<T>(t)));
        return exc_scan_l<I + 1>(op, std::forward<T>(t), std::move(next),
            std::move(acc)..., std::move(cur));
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto inc_scan_r(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == 0) return meta::make_tuple(std::move(cur), std::move(acc)...);
    else {
        auto next = invoke(op, adl_get<I - 1>(std::forward<T>(t)), cur);
        return inc_scan_r<I - 1>(op, std::forward<T>(t), std::move(next),
            std::move(cur), std::move(acc)...);
    }
}

template <sizetype I, class Op, class T, class Cur, class ... Acc>
raze_always_inline constexpr auto exc_scan_r(Op& op, T&& t, Cur cur, Acc ... acc) {
    if constexpr (I == 0) return meta::make_tuple(std::move(cur), std::move(acc)...);
    else {
        auto next = invoke(op, adl_get<I>(std::forward<T>(t)), cur);
        return exc_scan_r<I - 1>(op, std::forward<T>(t), std::move(next),
            std::move(cur), std::move(acc)...);
    }
}

struct plus_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) + std::forward<B>(b);
    }
};

struct multiplies_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) * std::forward<B>(b);
    }
};

struct bit_and_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) & std::forward<B>(b);
    }
};

struct bit_or_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) | std::forward<B>(b);
    }
};

struct bit_xor_op {
    template <class A, class B>
    raze_always_inline constexpr decltype(auto) operator()(A&& a, B&& b) const {
        return std::forward<A>(a) ^ std::forward<B>(b);
    }
};

struct min_op {
    template <class A, class B>
    raze_always_inline constexpr auto operator()(const A& a, const B& b) const {
        return b < a ? b : a;
    }
};

struct max_op {
    template <class A, class B>
    raze_always_inline constexpr auto operator()(const A& a, const B& b) const {
        return a < b ? b : a;
    }
};

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_left_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left(F&& f, T&& t) {
    if constexpr (size_v<T> == 1) return adl_get<0>(std::forward<T>(t));
    else return fold_left_impl<1, size_v<T>>(f, std::forward<T>(t), adl_get<0>(std::forward<T>(t)));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_left_index(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_left_index_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_right_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}

template <class F, non_empty_tuple_like T>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right(F&& f, T&& t) {
    constexpr sizetype n = size_v<T>;
    if constexpr (n == 1) return adl_get<0>(std::forward<T>(t));
    else return fold_right_impl<0, n - 1>(f, std::forward<T>(t), adl_get<n - 1>(std::forward<T>(t)));
}

template <class F, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr decltype(auto) fold_right_index(F&& f, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return std::forward<Init>(init);
    else return fold_right_index_impl<0, size_v<T>>(f, std::forward<T>(t), std::forward<Init>(init));
}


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

/**
 * @ingroup raze_meta_tuple_reduce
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
    return meta::inner_product(std::forward<T1>(t1), std::forward<T2>(t2), std::forward<Init>(init),
        [](auto&& a, auto&& b) { return std::forward<decltype(a)>(a) + std::forward<decltype(b)>(b); },
        [](auto&& a, auto&& b) { return std::forward<decltype(a)>(a) * std::forward<decltype(b)>(b); });
}

/**
 * @ingroup raze_meta_tuple_reduce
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
    return meta::inner_product(std::forward<T1>(t1), std::forward<T2>(t2), std::forward<Init>(init), __plus_op{}, __multiplies_op{});
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right inclusive prefix scan of `t` under `op`.
 *
 * For `t = (a, b, c)`, produces `(a, op(a, b), op(op(a, b), c))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @return `tuple` of inclusive prefix accumulations.
 */
template <class Op, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_left(Op&& op, T&& t) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else {
        auto first = adl_get<0>(std::forward<T>(t));
        return inc_scan_l<1>(op, std::forward<T>(t), std::move(first));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right inclusive prefix scan of `t` seeded with `init`.
 *
 * For `t = (a, b)`, produces `(op(init, a), op(op(init, a), b))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of seeded inclusive prefix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_left(Op&& op, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else {
        auto first = invoke(op, std::forward<Init>(init), adl_get<0>(std::forward<T>(t)));
        return inc_scan_l<1>(op, std::forward<T>(t), std::move(first));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the left-to-right exclusive prefix scan of `t` seeded with `init`.
 *
 * For `t = (a, b, c)`, produces `(init, op(init, a), op(op(init, a), b))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of exclusive prefix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto exclusive_scan_left(Op&& op, T&& t, Init&& init) {
    if constexpr (size_v<T> == 0) return tuple<>{};
    else return exc_scan_l<0>(op, std::forward<T>(t), std::forward<Init>(init));
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left inclusive suffix scan of `t` under `op`.
 *
 * For `t = (a, b, c)`, produces `(op(a, op(b, c)), op(b, c), c)`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @return `tuple` of inclusive suffix accumulations.
 */
template <class Op, tuple_like T>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_right(Op&& op, T&& t) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else {
        auto last = adl_get<n - 1>(std::forward<T>(t));
        return inc_scan_r<n - 1>(op, std::forward<T>(t), std::move(last));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left inclusive suffix scan of `t` seeded with `init`.
 *
 * For `t = (a, b)`, produces `(op(a, op(b, init)), op(b, init))`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of seeded inclusive suffix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto inclusive_scan_right(Op&& op, T&& t, Init&& init) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else {
        auto last = invoke(op, adl_get<n - 1>(std::forward<T>(t)), std::forward<Init>(init));
        return inc_scan_r<n - 1>(op, std::forward<T>(t), std::move(last));
    }
}

/**
 * @ingroup raze_meta_tuple_reduce
 * @brief Computes the right-to-left exclusive suffix scan of `t` seeded with `init`.
 *
 * For `t = (a, b, c)`, produces `(op(b, op(c, init)), op(c, init), init)`. Returns `tuple<>{}` for empty tuples.
 *
 * @tparam Op Binary scan operator.
 * @tparam T A `tuple_like` type.
 * @tparam Init Initial seed type.
 * @param op Binary scan operator.
 * @param t Source tuple-like object.
 * @param init Initial seed value.
 * @return `tuple` of exclusive suffix accumulations.
 */
template <class Op, tuple_like T, class Init>
raze_nodiscard raze_always_inline constexpr auto exclusive_scan_right(Op&& op, T&& t, Init&& init) {
    constexpr sizetype n = size_v<T>;

    if constexpr (n == 0) return tuple<>{};
    else return exc_scan_r<n - 1>(op, std::forward<T>(t), std::forward<Init>(init));
}

__RAZE_META_NAMESPACE_END
