#ifndef RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_LAZYCALLABLE_H_
#define RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_LAZYCALLABLE_H_
#include <src/raze/meta/expr/eval/Eval.h>

__RAZE_META_NAMESPACE_BEGIN

struct target_identity {
    using is_transparent = void;

    template <class T>
    raze_nodiscard raze_always_inline constexpr T&& operator()(T&& x) const noexcept {
        return std::forward<T>(x);
    }
};

template <class T>
concept target_identity_like =
    std::same_as<std::remove_cvref_t<T>, std::identity> ||
    std::same_as<std::remove_cvref_t<T>, target_identity>;

struct target_equal_to {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) == std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) == std::forward<B>(b)))
    {
        return std::forward<A>(a) == std::forward<B>(b);
    }
};

template <class T>
concept target_equal_to_like =
    std::same_as<std::remove_cvref_t<T>, std::equal_to<>> ||
    std::same_as<std::remove_cvref_t<T>, std::ranges::equal_to> ||
    std::same_as<std::remove_cvref_t<T>, target_equal_to>;

struct target_not_equal_to {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) != std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) != std::forward<B>(b)))
    {
        return std::forward<A>(a) != std::forward<B>(b);
    }
};

struct target_less {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) < std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) < std::forward<B>(b)))
    {
        return std::forward<A>(a) < std::forward<B>(b);
    }
};

struct target_greater {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) > std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) > std::forward<B>(b)))
    {
        return std::forward<A>(a) > std::forward<B>(b);
    }
};

struct target_less_equal {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) <= std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) <= std::forward<B>(b)))
    {
        return std::forward<A>(a) <= std::forward<B>(b);
    }
};

struct target_greater_equal {
    using is_transparent = void;
    template <class A, class B>
        requires requires(A&& a, B&& b) { std::forward<A>(a) >= std::forward<B>(b); }
    raze_nodiscard raze_always_inline constexpr auto operator()(A&& a, B&& b) const
        noexcept(noexcept(std::forward<A>(a) >= std::forward<B>(b)))
    {
        return std::forward<A>(a) >= std::forward<B>(b);
    }
};

template <class Orig>
raze_always_inline constexpr decltype(auto) rebind_std_callable_for_target(Orig&& o) noexcept {
    using Clean = std::remove_cvref_t<Orig>;
    if constexpr (std::same_as<Clean, std::identity>)              return target_identity{};
    else if constexpr (std::same_as<Clean, std::equal_to<void>>)   return target_equal_to{};
    else if constexpr (std::same_as<Clean, std::not_equal_to<void>>) return target_not_equal_to{};
    else if constexpr (std::same_as<Clean, std::less<void>>)       return target_less{};
    else if constexpr (std::same_as<Clean, std::greater<void>>)    return target_greater{};
    else if constexpr (std::same_as<Clean, std::less_equal<void>>) return target_less_equal{};
    else if constexpr (std::same_as<Clean, std::greater_equal<void>>) return target_greater_equal{};
    else                                                           return std::forward<Orig>(o);
}

// Scalar overloads omit raze_always_inline when they might still be invoked from non-target code,
// while SIMD/VLA overloads use raze_always_inline inside target passes.
template <class OrigFn, class Ast>
struct lazy_unary_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast    _ast;

    template <class V>
        requires (vx::simd_or_mask_type<V> || vx::vla_simd_or_mask_type<V> || vx::vla_ref_type<V>)
    raze_always_inline constexpr auto operator()(const V& v) const noexcept {
        if constexpr (vx::vla_ref_type<V>) {
            if constexpr (vx::is_rvv_vla_active_v)
                return __RAZE_META_NS::eval_expr_pred(v._pg, _ast, v._raw);
            else
                return __RAZE_META_NS::eval_expr(_ast, v._raw);
        }
        else {
            return __RAZE_META_NS::eval_expr(_ast, v);
        }
    }

    template <class X>
        requires (!vx::simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::vla_simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::vla_ref_type<std::remove_cvref_t<X>> &&
                  !expr_node<std::remove_cvref_t<X>>)
    constexpr decltype(auto) operator()(X&& x) const {
        return _orig(std::forward<X>(x));
    }
};

template <class OrigFn, class Ast>
struct lazy_binary_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast    _ast;

    template <class V1, class V2>
        requires (vx::simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::simd_or_mask_type<std::remove_cvref_t<V2>> ||
                  vx::vla_simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::vla_simd_or_mask_type<std::remove_cvref_t<V2>> ||
                  vx::vla_ref_type<std::remove_cvref_t<V1>> ||
                  vx::vla_ref_type<std::remove_cvref_t<V2>>)
    raze_always_inline constexpr auto operator()(const V1& v1, const V2& v2) const noexcept {
        if constexpr (vx::vla_ref_type<V1> || vx::vla_ref_type<V2>) {
            if constexpr (vx::is_rvv_vla_active_v)
                return __RAZE_META_NS::eval_expr_pred(vx::vla_extract_pg(v1, v2), _ast, vx::vla_unwrap(v1), vx::vla_unwrap(v2));
            else
                return __RAZE_META_NS::eval_expr(_ast, vx::vla_unwrap(v1), vx::vla_unwrap(v2));
        }
        else {
            return __RAZE_META_NS::eval_expr(_ast, v1, v2);
        }
    }

    template <class X, class Y>
        requires (!vx::simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::simd_or_mask_type<std::remove_cvref_t<Y>> &&
                  !vx::vla_simd_or_mask_type<std::remove_cvref_t<X>> &&
                  !vx::vla_simd_or_mask_type<std::remove_cvref_t<Y>> &&
                  !vx::vla_ref_type<std::remove_cvref_t<X>> &&
                  !vx::vla_ref_type<std::remove_cvref_t<Y>> &&
                  !expr_node<std::remove_cvref_t<X>> &&
                  !expr_node<std::remove_cvref_t<Y>>)
    constexpr decltype(auto) operator()(X&& x, Y&& y) const {
        return _orig(std::forward<X>(x), std::forward<Y>(y));
    }
};

template <class OrigFn, class Ast1, class Ast2>
struct lazy_dual_callable {
    raze_no_unique_address OrigFn _orig;
    raze_no_unique_address Ast1   _ast1;
    raze_no_unique_address Ast2   _ast2;

    template <class V>
        requires (vx::simd_or_mask_type<V> || vx::vla_simd_or_mask_type<V> || vx::vla_ref_type<V>)
    raze_always_inline constexpr auto operator()(const V& v) const noexcept {
        if constexpr (vx::vla_ref_type<V>) {
            if constexpr (vx::is_rvv_vla_active_v)
                return __RAZE_META_NS::eval_expr_pred(v._pg, _ast1, v._raw);
            else
                return __RAZE_META_NS::eval_expr(_ast1, v._raw);
        }
        else {
            return __RAZE_META_NS::eval_expr(_ast1, v);
        }
    }

    template <class V1, class V2>
        requires (vx::simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::simd_or_mask_type<std::remove_cvref_t<V2>> ||
                  vx::vla_simd_or_mask_type<std::remove_cvref_t<V1>> ||
                  vx::vla_simd_or_mask_type<std::remove_cvref_t<V2>> ||
                  vx::vla_ref_type<std::remove_cvref_t<V1>> ||
                  vx::vla_ref_type<std::remove_cvref_t<V2>>)
    raze_always_inline constexpr auto operator()(const V1& v1, const V2& v2) const noexcept {
        if constexpr (vx::vla_ref_type<V1> || vx::vla_ref_type<V2>) {
            if constexpr (vx::is_rvv_vla_active_v)
                return __RAZE_META_NS::eval_expr_pred(vx::vla_extract_pg(v1, v2), _ast2, vx::vla_unwrap(v1), vx::vla_unwrap(v2));
            else
                return __RAZE_META_NS::eval_expr(_ast2, vx::vla_unwrap(v1), vx::vla_unwrap(v2));
        }
        else {
            return __RAZE_META_NS::eval_expr(_ast2, v1, v2);
        }
    }

    template <class... Xs>
        requires (!(vx::simd_or_mask_type<std::remove_cvref_t<Xs>> || ...) &&
                  !(vx::vla_simd_or_mask_type<std::remove_cvref_t<Xs>> || ...) &&
                  !(vx::vla_ref_type<std::remove_cvref_t<Xs>> || ...) &&
                  !(expr_node<std::remove_cvref_t<Xs>> || ...))
    constexpr decltype(auto) operator()(Xs&&... xs) const {
        return _orig(std::forward<Xs>(xs)...);
    }
};

template <class T> struct is_lazy_callable_trait : std::false_type {};
template <class O, class A> struct is_lazy_callable_trait<lazy_unary_callable<O, A>> : std::true_type {};
template <class O, class A> struct is_lazy_callable_trait<lazy_binary_callable<O, A>> : std::true_type {};
template <class O, class A1, class A2> struct is_lazy_callable_trait<lazy_dual_callable<O, A1, A2>> : std::true_type {};

template <class T>
concept is_lazy_callable = is_lazy_callable_trait<std::remove_cvref_t<T>>::value;

template <class T> struct unwrap_lazy_callable { using type = T; };
template <class O, class A> struct unwrap_lazy_callable<lazy_unary_callable<O, A>> { using type = O; };
template <class O, class A> struct unwrap_lazy_callable<lazy_binary_callable<O, A>> { using type = O; };
template <class O, class A1, class A2> struct unwrap_lazy_callable<lazy_dual_callable<O, A1, A2>> { using type = O; };

template <class T>
using unwrap_lazy_callable_t = typename unwrap_lazy_callable<std::remove_cvref_t<T>>::type;

template <class Arg>
raze_always_inline constexpr decltype(auto) unpack_ast_arg(Arg&& arg) noexcept {
#if !defined(raze_cpp_msvc_only) && !defined(raze_cpp_nvhpc)
    using Clean = std::remove_cvref_t<Arg>;

    if constexpr (is_ast_pack<Clean>) {
        using ReboundOrig = std::remove_cvref_t<decltype(__RAZE_META_NS::rebind_std_callable_for_target(std::forward<Arg>(arg).orig()))>;
        using Ast1 = std::remove_cvref_t<decltype(std::declval<Clean>().ast1())>;
        using Ast2 = std::remove_cvref_t<decltype(std::declval<Clean>().ast2())>;

        if constexpr (!std::same_as<Ast1, no_ast> && !std::same_as<Ast2, no_ast>)
            return lazy_dual_callable<ReboundOrig, Ast1, Ast2>{ __RAZE_META_NS::rebind_std_callable_for_target(std::forward<Arg>(arg).orig()), std::forward<Arg>(arg).ast1(), std::forward<Arg>(arg).ast2() };
        else if constexpr (!std::same_as<Ast1, no_ast>)
            return lazy_unary_callable<ReboundOrig, Ast1>{ __RAZE_META_NS::rebind_std_callable_for_target(std::forward<Arg>(arg).orig()), std::forward<Arg>(arg).ast1() };
        else
            return lazy_binary_callable<ReboundOrig, Ast2>{ __RAZE_META_NS::rebind_std_callable_for_target(std::forward<Arg>(arg).orig()), std::forward<Arg>(arg).ast2() };
    }
    else if constexpr (std::same_as<Clean, std::identity> ||
                       std::same_as<Clean, std::equal_to<void>> ||
                       std::same_as<Clean, std::not_equal_to<void>> ||
                       std::same_as<Clean, std::less<void>> ||
                       std::same_as<Clean, std::greater<void>> ||
                       std::same_as<Clean, std::less_equal<void>> ||
                       std::same_as<Clean, std::greater_equal<void>>)
    {
        return rebind_std_callable_for_target(std::forward<Arg>(arg));
    }
    else
#endif
    {
        return std::forward<Arg>(arg);
    }
}

__RAZE_META_NAMESPACE_END
#endif
