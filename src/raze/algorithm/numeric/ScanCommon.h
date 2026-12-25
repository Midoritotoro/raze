#ifndef RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_SCANCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_ALGORITHM_NUMERIC_SCANCOMMON_H_
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/numeric/ReduceTraits.h>
#include <src/raze/vx/hw/configurable/memory/Load.h>
#include <src/raze/vx/hw/configurable/memory/Store.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideRight.h>
#include <src/raze/vx/hw/configurable/shuffle/SlideRightMerge.h>
#include <src/raze/vx/hw/configurable/shuffle/Splat.h>

__RAZE_ALGORITHM_NAMESPACE_BEGIN

template <class Traits, class T, class BinaryOp>
consteval bool scan_op_vectorizable() noexcept {
    if constexpr (!vectorizable_value_type<T>) return false;
    else {
        constexpr reduce_op op = classify_reduce_op<BinaryOp, T>();
        if constexpr (op == reduce_op::add || op == reduce_op::mul)
            return !std::floating_point<T> || !options::is_strict<Traits>();
        else if constexpr (std::integral<T> && (op == reduce_op::bit_and || op == reduce_op::bit_or || op == reduce_op::bit_xor))
            return true;
        else return false;
    }
}

template <reduce_op Op, class V>
raze_always_inline V simd_scan_combine(const V& a, const V& b) noexcept {
    if constexpr (Op == reduce_op::add)          return vx::add(a, b);
    else if constexpr (Op == reduce_op::mul)     return vx::mul(a, b);
    else if constexpr (Op == reduce_op::bit_and) return vx::bit_and(a, b);
    else if constexpr (Op == reduce_op::bit_or)  return vx::bit_or(a, b);
    else                                         return vx::bit_xor(a, b);
}

template <reduce_op Op, class V>
raze_always_inline V simd_prefix_scan(V v) noexcept {
    using T = typename V::value_type;
    constexpr bool zero_id = (Op == reduce_op::add || Op == reduce_op::bit_or || Op == reduce_op::bit_xor);
    const auto run_step = [&](auto shift) raze_always_inline_lambda {
        if constexpr (zero_id) v = simd_scan_combine<Op>(v, vx::slide_right(v, shift));
        else {
            const auto id_v = vx::broadcast<V>(reduce_identity<Op, T>());
            v = simd_scan_combine<Op>(v, vx::slide_right_merge(v, id_v, shift));
        }
    };
    if constexpr (V::size() > 1)  run_step(std::integral_constant<sizetype, 1>{});
    if constexpr (V::size() > 2)  run_step(std::integral_constant<sizetype, 2>{});
    if constexpr (V::size() > 4)  run_step(std::integral_constant<sizetype, 4>{});
    if constexpr (V::size() > 8)  run_step(std::integral_constant<sizetype, 8>{});
    if constexpr (V::size() > 16) run_step(std::integral_constant<sizetype, 16>{});
    if constexpr (V::size() > 32) run_step(std::integral_constant<sizetype, 32>{});
    return v;
}

template <class Op, class T>
consteval bool is_adj_diff_std_op() noexcept {
    using clean_op = unwrap_reduce_op_t<Op>;
    return is_std_op_v<std::minus, clean_op, T>
        || is_std_op_v<std::plus, clean_op, T>
        || is_std_op_v<std::multiplies, clean_op, T>
        || (std::integral<T> && is_std_op_v<std::bit_xor, clean_op, T>);
}

template <class Op, class T, class V>
raze_always_inline V adj_diff_combine(Op& op, const V& cur, const V& prev) noexcept {
    using clean_op = unwrap_reduce_op_t<Op>;
    if constexpr (is_std_op_v<std::minus, clean_op, T>)                          return cur - prev;
    else if constexpr (is_std_op_v<std::plus, clean_op, T>)                      return cur + prev;
    else if constexpr (is_std_op_v<std::multiplies, clean_op, T>)                return cur * prev;
    else if constexpr (std::integral<T> && is_std_op_v<std::bit_xor, clean_op, T>) return cur ^ prev;
    else return op(cur, prev);
}

__RAZE_ALGORITHM_NAMESPACE_END
#endif
