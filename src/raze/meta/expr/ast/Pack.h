#pragma once

#include <src/raze/meta/expr/ast/Node.h>
#include <functional>

namespace raze::meta {

struct no_ast {};

template <class OrigFn, class UnaryAst, class BinaryAst>
struct ast_pack : expr_slot<0, OrigFn>, expr_slot<1, UnaryAst>, expr_slot<2, BinaryAst> {
    constexpr ast_pack(OrigFn orig, UnaryAst ast1, BinaryAst ast2)
        noexcept(std::is_nothrow_move_constructible_v<OrigFn> &&
                 std::is_nothrow_move_constructible_v<UnaryAst> &&
                 std::is_nothrow_move_constructible_v<BinaryAst>)
        : expr_slot<0, OrigFn>(std::move(orig)),
          expr_slot<1, UnaryAst>(std::move(ast1)),
          expr_slot<2, BinaryAst>(std::move(ast2)) {}

    raze_always_inline constexpr decltype(auto) orig() const& noexcept { return expr_slot<0, OrigFn>::get(); }
    raze_always_inline constexpr decltype(auto) ast1() const& noexcept { return expr_slot<1, UnaryAst>::get(); }
    raze_always_inline constexpr decltype(auto) ast2() const& noexcept { return expr_slot<2, BinaryAst>::get(); }
    raze_always_inline constexpr decltype(auto) orig() && noexcept { return std::move(*this).expr_slot<0, OrigFn>::get(); }
    raze_always_inline constexpr decltype(auto) ast1() && noexcept { return std::move(*this).expr_slot<1, UnaryAst>::get(); }
    raze_always_inline constexpr decltype(auto) ast2() && noexcept { return std::move(*this).expr_slot<2, BinaryAst>::get(); }

    raze_always_inline constexpr auto operator()(placeholder<0>) const noexcept
        requires (!std::same_as<UnaryAst, no_ast>)
    {
        return ast1();
    }

    raze_always_inline constexpr auto operator()(placeholder<0>, placeholder<1>) const noexcept
        requires (!std::same_as<BinaryAst, no_ast>)
    {
        return ast2();
    }

    template <class... Args>
    raze_always_inline constexpr decltype(auto) operator()(Args&&... args) const
        requires ((!(expr_node<std::remove_cvref_t<Args>> || ...)) &&
            (!(requires { typename std::remove_cvref_t<Args>::abi_type; } || ...)) &&
            std::invocable<const OrigFn&, Args...>)
    {
        return std::invoke(orig(), std::forward<Args>(args)...);
    }
};

template <class T> struct is_ast_pack_trait : std::false_type {};
template <class O, class U, class B> struct is_ast_pack_trait<ast_pack<O, U, B>> : std::true_type {};

template <class T>
concept is_ast_pack = is_ast_pack_trait<std::remove_cvref_t<T>>::value;

template <class Fn>
raze_always_inline constexpr decltype(auto) make_ast_pack(Fn&& fn) {
    using Clean = std::remove_cvref_t<Fn>;
    if constexpr (std::is_arithmetic_v<Clean> || std::is_enum_v<Clean> ||
                  std::is_pointer_v<Clean> || std::is_member_pointer_v<Clean> ||
                  std::is_same_v<Clean, std::identity> || is_ast_pack<Clean>)
    {
        return std::forward<Fn>(fn);
    }
    else {
        constexpr bool can1 = requires(const Clean& f) {
            { std::invoke(f, placeholder<0>{}) } -> expr_node;
        };
        constexpr bool can2 = requires(const Clean& f) {
            { std::invoke(f, placeholder<0>{}, placeholder<1>{}) } -> expr_node;
        };

        if constexpr (can1 && can2) {
            auto ast1 = std::invoke(std::as_const(fn), placeholder<0>{});
            auto ast2 = std::invoke(std::as_const(fn), placeholder<0>{}, placeholder<1>{});
            return ast_pack<Clean, decltype(ast1), decltype(ast2)>(
                std::forward<Fn>(fn), std::move(ast1), std::move(ast2)
            );
        }
        else if constexpr (can1) {
            auto ast1 = std::invoke(std::as_const(fn), placeholder<0>{});
            return ast_pack<Clean, decltype(ast1), no_ast>(
                std::forward<Fn>(fn), std::move(ast1), no_ast{}
            );
        }
        else if constexpr (can2) {
            auto ast2 = std::invoke(std::as_const(fn), placeholder<0>{}, placeholder<1>{});
            return ast_pack<Clean, no_ast, decltype(ast2)>(
                std::forward<Fn>(fn), no_ast{}, std::move(ast2)
            );
        }
        else {
            return std::forward<Fn>(fn);
        }
    }
}

} // namespace raze::meta

