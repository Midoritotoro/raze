#pragma once

#include <src/raze/meta/expr/ast/Node.h>
#include <src/raze/meta/expr/ast/Ops.h>

namespace raze::meta {

template <class OpTag, class A0, class A1>
struct lazy_masked_callable_m;

template <class OpTag, class M>
struct lazy_masked_callable_z {
    M _mask;

    template <class Alt>
    raze_nodiscard raze_always_inline constexpr auto operator[](const Alt& alt) const noexcept
        requires (!std::is_empty_v<Alt> || expr_node<Alt>)
    {
        return lazy_masked_callable_m<OpTag, M, Alt>{ _mask, alt };
    }

    template <class... Args>
    raze_nodiscard raze_always_inline constexpr auto operator()(const Args&... args) const noexcept 
        requires (sizeof...(Args) >= 1 && sizeof...(Args) <= 3)
    {
        return make_expr<expr_ops::masked_op<OpTag, false>>(_mask, args...);
    }
};

template <class OpTag, class A0, class A1>
struct lazy_masked_callable_m {
    A0 _0;
    A1 _1;

    template <class... Args>
    raze_nodiscard raze_always_inline constexpr auto operator()(const Args&... args) const noexcept
        requires (sizeof...(Args) >= 1 && sizeof...(Args) <= 3)
    {
        return make_expr<expr_ops::masked_op<OpTag, true>>(_0, _1, args...);
    }
};

template <expr_node A>
raze_nodiscard raze_always_inline constexpr auto operator+(const A& a) noexcept {
    return a;
}

template <expr_node A>
raze_nodiscard raze_always_inline constexpr auto operator-(const A& a) noexcept {
    return make_expr<expr_ops::neg_op>(a);
}

template <expr_node A>
raze_nodiscard raze_always_inline constexpr auto operator~(const A& a) noexcept {
    return make_expr<expr_ops::bit_not_op>(a);
}

template <expr_node A>
raze_nodiscard raze_always_inline constexpr auto operator!(const A& a) noexcept {
    return make_expr<expr_ops::logical_not_op>(a);
}

#define __RAZE_EXPR_BIN_OP(SYM, TAG)                                                            \
template <class A, class B>                                                                     \
    requires any_expr_node_v<A, B>                                                              \
raze_nodiscard raze_always_inline constexpr auto operator SYM(const A& a, const B& b) noexcept {\
    return make_expr<expr_ops::TAG>(a, b);                                                      \
}

__RAZE_EXPR_BIN_OP(+,  add_op)
__RAZE_EXPR_BIN_OP(-,  sub_op)
__RAZE_EXPR_BIN_OP(*,  mul_op)
__RAZE_EXPR_BIN_OP(/,  div_op)
__RAZE_EXPR_BIN_OP(%,  rem_op)
__RAZE_EXPR_BIN_OP(&,  bit_and_op)
__RAZE_EXPR_BIN_OP(|,  bit_or_op)
__RAZE_EXPR_BIN_OP(^,  bit_xor_op)
__RAZE_EXPR_BIN_OP(<<, shl_op)
__RAZE_EXPR_BIN_OP(>>, shr_op)
__RAZE_EXPR_BIN_OP(==, eq_op)
__RAZE_EXPR_BIN_OP(!=, neq_op)
__RAZE_EXPR_BIN_OP(<,  lt_op)
__RAZE_EXPR_BIN_OP(<=, le_op)
__RAZE_EXPR_BIN_OP(>,  gt_op)
__RAZE_EXPR_BIN_OP(>=, ge_op)
__RAZE_EXPR_BIN_OP(&&, logical_and_op)
__RAZE_EXPR_BIN_OP(||, logical_or_op)

#undef __RAZE_EXPR_BIN_OP

} // namespace raze::meta

