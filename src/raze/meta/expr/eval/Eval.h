#ifndef RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_EVAL_H_
#define RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_EVAL_H_
#include <src/raze/meta/expr/eval/Invoke.h>
#include <src/raze/meta/tuple/storage/Pack.h>

__RAZE_META_NAMESPACE_BEGIN

template <class Node, class... Vs>
raze_always_inline constexpr decltype(auto) eval_expr(const Node& node, const Vs&... vs) noexcept;

template <class Node, class... Vs>
raze_always_inline constexpr decltype(auto) eval_expr(const Node& node, const Vs&... vs) noexcept {
    using Clean = std::remove_cvref_t<Node>;

    if constexpr (is_placeholder_v<Clean>) {
        return nth_arg<Clean::index>(vs...);
    }
    else if constexpr (is_expr_v<Clean>) {
        using Op = typename Clean::op_type;
        if constexpr (Clean::arity == 1)
            return expr_detail::dispatch_eval(Op{}, __RAZE_META_NS::eval_expr(node.arg0(), vs...));
        else if constexpr (Clean::arity == 2)
            return expr_detail::dispatch_eval(Op{}, __RAZE_META_NS::eval_expr(node.arg0(), vs...), __RAZE_META_NS::eval_expr(node.arg1(), vs...));
        else if constexpr (Clean::arity == 3)
            return expr_detail::dispatch_eval(Op{}, __RAZE_META_NS::eval_expr(node.arg0(), vs...), __RAZE_META_NS::eval_expr(node.arg1(), vs...), __RAZE_META_NS::eval_expr(node.arg2(), vs...));
        else if constexpr (Clean::arity == 4)
            return expr_detail::dispatch_eval(Op{}, __RAZE_META_NS::eval_expr(node.arg0(), vs...), __RAZE_META_NS::eval_expr(node.arg1(), vs...), __RAZE_META_NS::eval_expr(node.arg2(), vs...), __RAZE_META_NS::eval_expr(node.arg3(), vs...));
        else
            return expr_detail::dispatch_eval(Op{}, __RAZE_META_NS::eval_expr(node.arg0(), vs...), __RAZE_META_NS::eval_expr(node.arg1(), vs...), __RAZE_META_NS::eval_expr(node.arg2(), vs...), __RAZE_META_NS::eval_expr(node.arg3(), vs...), __RAZE_META_NS::eval_expr(node.arg4(), vs...));
    }
    else {
        return node;
    }
}

template <class Pg, class Node, class... Vs>
raze_always_inline constexpr decltype(auto) eval_expr_pred(const Pg& pg, const Node& node, const Vs&... vs) noexcept {
    using Clean = std::remove_cvref_t<Node>;

    if constexpr (is_placeholder_v<Clean>) {
        return nth_arg<Clean::index>(vs...);
    }
    else if constexpr (is_expr_v<Clean>) {
        using Op = typename Clean::op_type;
        if constexpr (Clean::arity == 1)
            return expr_detail::dispatch_eval_pred(pg, Op{}, __RAZE_META_NS::eval_expr_pred(pg, node.arg0(), vs...));
        else if constexpr (Clean::arity == 2)
            return expr_detail::dispatch_eval_pred(pg, Op{}, __RAZE_META_NS::eval_expr_pred(pg, node.arg0(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg1(), vs...));
        else if constexpr (Clean::arity == 3)
            return expr_detail::dispatch_eval_pred(pg, Op{}, __RAZE_META_NS::eval_expr_pred(pg, node.arg0(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg1(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg2(), vs...));
        else if constexpr (Clean::arity == 4)
            return expr_detail::dispatch_eval_pred(pg, Op{}, __RAZE_META_NS::eval_expr_pred(pg, node.arg0(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg1(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg2(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg3(), vs...));
        else
            return expr_detail::dispatch_eval_pred(pg, Op{}, __RAZE_META_NS::eval_expr_pred(pg, node.arg0(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg1(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg2(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg3(), vs...), __RAZE_META_NS::eval_expr_pred(pg, node.arg4(), vs...));
    }
    else {
        return node;
    }
}

__RAZE_META_NAMESPACE_END
#endif
