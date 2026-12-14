#pragma once

#include <src/raze/meta/expr/ast/Node.h>
#include <src/raze/meta/expr/ast/Ops.h>
#include <src/raze/vx/VlaTypes.h>

#define RAZE_LAZY_UNARY_OP(TAG)                                                           \
    using expr_op = ::raze::meta::expr_ops::TAG;                                          \
    template <::raze::meta::expr_node E>                                                  \
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {\
        return ::raze::meta::make_expr<expr_op>(x);                                       \
    }                                                                                     \
    template <::raze::vx::vla_ref_type R>                                                 \
    raze_nodiscard raze_always_inline auto operator()(const R& x) const noexcept {        \
        if constexpr (::raze::vx::is_rvv_vla_active_v) {                                  \
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;          \
            if constexpr (!::raze::options::complete_mask<::raze::options::fetch_t<::raze::options::condition_key, _raze_opts_t>>) {\
                const auto _raze_pg = ::raze::vx::vla_extract_pg(x);                      \
                if constexpr (requires { (*this)[_raze_pg](x._raw); })                    \
                    return (*this)[_raze_pg](x._raw);                                     \
            }                                                                             \
        }                                                                                 \
        return (*this)(x._raw);                                                           \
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
    }                                                                                     \
    template <class A, class B>                                                           \
        requires ((::raze::vx::vla_ref_type<A> || ::raze::vx::vla_ref_type<B>) &&         \
                  !::raze::meta::any_expr_node_v<A, B>)                                   \
    raze_nodiscard raze_always_inline auto operator()(                                    \
        const A& x, const B& y) const noexcept                                            \
    {                                                                                     \
        if constexpr (::raze::vx::is_rvv_vla_active_v) {                                  \
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;          \
            if constexpr (!::raze::options::complete_mask<::raze::options::fetch_t<::raze::options::condition_key, _raze_opts_t>>) {\
                const auto _raze_pg = ::raze::vx::vla_extract_pg(x, y);                   \
                if constexpr (requires { (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y)); })\
                    return (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y));\
            }                                                                             \
        }                                                                                 \
        return (*this)(::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y));             \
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
    }                                                                                     \
    template <class A, class B, class C>                                                  \
        requires ((::raze::vx::vla_ref_type<A> || ::raze::vx::vla_ref_type<B> ||          \
                   ::raze::vx::vla_ref_type<C>) &&                                        \
                  !::raze::meta::any_expr_node_v<A, B, C>)                                \
    raze_nodiscard raze_always_inline auto operator()(                                    \
        const A& x, const B& y, const C& z) const noexcept                                \
    {                                                                                     \
        if constexpr (::raze::vx::is_rvv_vla_active_v) {                                  \
            using _raze_opts_t = std::remove_cvref_t<decltype(this->options())>;          \
            if constexpr (!::raze::options::complete_mask<::raze::options::fetch_t<::raze::options::condition_key, _raze_opts_t>>) {\
                const auto _raze_pg = ::raze::vx::vla_extract_pg(x, y, z);                \
                if constexpr (requires { (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y), ::raze::vx::vla_unwrap(z)); })\
                    return (*this)[_raze_pg](::raze::vx::vla_unwrap(x), ::raze::vx::vla_unwrap(y), ::raze::vx::vla_unwrap(z));\
            }                                                                             \
        }                                                                                 \
        return (*this)(::raze::vx::vla_unwrap(x),                                         \
                       ::raze::vx::vla_unwrap(y),                                         \
                       ::raze::vx::vla_unwrap(z));                                        \
    }
