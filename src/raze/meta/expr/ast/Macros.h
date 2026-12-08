#pragma once

#include <src/raze/meta/expr/ast/Node.h>
#include <src/raze/meta/expr/ast/Ops.h>

#define RAZE_LAZY_UNARY_OP(TAG)                                                           \
    using expr_op = ::raze::meta::expr_ops::TAG;                                          \
    template <::raze::meta::expr_node E>                                                  \
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {\
        return ::raze::meta::make_expr<expr_op>(x);                                       \
    }

#define RAZE_LAZY_BINARY_OP(TAG)                                                          \
    using expr_op = ::raze::meta::expr_ops::TAG;                                          \
    template <class A, class B>                                                           \
        requires (::raze::meta::any_expr_node_v<A, B> &&                                  \
                  !::raze::vx::simd_or_mask_type<A> && !::raze::vx::simd_or_mask_type<B> && \
                  !::raze::vx::vla_simd_or_mask_type<A> && !::raze::vx::vla_simd_or_mask_type<B>) \
    raze_nodiscard raze_always_inline constexpr auto operator()(                          \
        const A& x, const B& y) const noexcept                                            \
    {                                                                                     \
        return ::raze::meta::make_expr<expr_op>(x, y);                                    \
    }

#define RAZE_LAZY_TERNARY_OP(TAG)                                                         \
    using expr_op = ::raze::meta::expr_ops::TAG;                                          \
    template <class A, class B, class C>                                                  \
        requires (::raze::meta::any_expr_node_v<A, B, C> &&                               \
                  !::raze::vx::simd_or_mask_type<A> &&                                    \
                  !::raze::vx::simd_or_mask_type<B> &&                                    \
                  !::raze::vx::simd_or_mask_type<C> &&                                    \
                  !::raze::vx::vla_simd_or_mask_type<A> &&                                \
                  !::raze::vx::vla_simd_or_mask_type<B> &&                                \
                  !::raze::vx::vla_simd_or_mask_type<C>)                                  \
    raze_nodiscard raze_always_inline constexpr auto operator()(                          \
        const A& x, const B& y, const C& z) const noexcept                                \
    {                                                                                     \
        return ::raze::meta::make_expr<expr_op>(x, y, z);                                 \
    }

