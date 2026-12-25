#pragma once

#include <src/raze/compatibility/Compatibility.h>
#include <src/raze/meta/expr/ast/Placeholder.h>
#include <concepts>
#include <type_traits>
#include <utility>

namespace raze::meta {

template <sizetype Slot, class T,
    bool Empty = std::is_empty_v<T> && !std::is_final_v<T> && std::is_trivially_default_constructible_v<T>>
struct expr_slot {
    T _value;
    constexpr expr_slot() noexcept(std::is_nothrow_default_constructible_v<T>) = default;
    constexpr explicit expr_slot(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) : _value(v) {}
    constexpr explicit expr_slot(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) : _value(std::move(v)) {}
    raze_always_inline constexpr const T& get() const& noexcept { return _value; }
    raze_always_inline constexpr T&& get() && noexcept { return std::move(_value); }
};

template <sizetype Slot, class T>
struct expr_slot<Slot, T&, false> {
    T& _value;
    constexpr explicit expr_slot(T& v) noexcept : _value(v) {}
    raze_always_inline constexpr T& get() const& noexcept { return _value; }
    raze_always_inline constexpr T& get() && noexcept { return _value; }
};

template <sizetype Slot, class T>
struct expr_slot<Slot, T, true> {
    constexpr expr_slot() noexcept = default;
    constexpr explicit expr_slot(const T&) noexcept {}
    raze_always_inline static constexpr T get() noexcept { return T{}; }
};

template <class Op, class... Args>
struct expr;

template <class Op, class A0>
struct expr<Op, A0> : expr_slot<0, A0> {
    using op_type = Op;
    static constexpr sizetype arity = 1;
    constexpr expr() = default;
    constexpr explicit expr(const A0& a0) noexcept(std::is_nothrow_copy_constructible_v<A0>)
        : expr_slot<0, A0>(a0) {}
    raze_always_inline constexpr decltype(auto) arg0() const noexcept { return expr_slot<0, A0>::get(); }
};

template <class Op, class A0, class A1>
struct expr<Op, A0, A1> : expr_slot<0, A0>, expr_slot<1, A1> {
    using op_type = Op;
    static constexpr sizetype arity = 2;
    constexpr expr() = default;
    constexpr expr(const A0& a0, const A1& a1)
        noexcept(std::is_nothrow_copy_constructible_v<A0> && std::is_nothrow_copy_constructible_v<A1>)
        : expr_slot<0, A0>(a0), expr_slot<1, A1>(a1) {}
    raze_always_inline constexpr decltype(auto) arg0() const noexcept { return expr_slot<0, A0>::get(); }
    raze_always_inline constexpr decltype(auto) arg1() const noexcept { return expr_slot<1, A1>::get(); }
};

template <class Op, class A0, class A1, class A2>
struct expr<Op, A0, A1, A2> : expr_slot<0, A0>, expr_slot<1, A1>, expr_slot<2, A2> {
    using op_type = Op;
    static constexpr sizetype arity = 3;
    constexpr expr() = default;
    constexpr expr(const A0& a0, const A1& a1, const A2& a2)
        noexcept(std::is_nothrow_copy_constructible_v<A0> && std::is_nothrow_copy_constructible_v<A1> &&
                 std::is_nothrow_copy_constructible_v<A2>)
        : expr_slot<0, A0>(a0), expr_slot<1, A1>(a1), expr_slot<2, A2>(a2) {}
    raze_always_inline constexpr decltype(auto) arg0() const noexcept { return expr_slot<0, A0>::get(); }
    raze_always_inline constexpr decltype(auto) arg1() const noexcept { return expr_slot<1, A1>::get(); }
    raze_always_inline constexpr decltype(auto) arg2() const noexcept { return expr_slot<2, A2>::get(); }
};

template <class Op, class A0, class A1, class A2, class A3>
struct expr<Op, A0, A1, A2, A3> : expr_slot<0, A0>, expr_slot<1, A1>, expr_slot<2, A2>, expr_slot<3, A3> {
    using op_type = Op;
    static constexpr sizetype arity = 4;
    constexpr expr() = default;
    constexpr expr(const A0& a0, const A1& a1, const A2& a2, const A3& a3)
        noexcept(std::is_nothrow_copy_constructible_v<A0> && std::is_nothrow_copy_constructible_v<A1> &&
                 std::is_nothrow_copy_constructible_v<A2> && std::is_nothrow_copy_constructible_v<A3>)
        : expr_slot<0, A0>(a0), expr_slot<1, A1>(a1), expr_slot<2, A2>(a2), expr_slot<3, A3>(a3) {}
    raze_always_inline constexpr decltype(auto) arg0() const noexcept { return expr_slot<0, A0>::get(); }
    raze_always_inline constexpr decltype(auto) arg1() const noexcept { return expr_slot<1, A1>::get(); }
    raze_always_inline constexpr decltype(auto) arg2() const noexcept { return expr_slot<2, A2>::get(); }
    raze_always_inline constexpr decltype(auto) arg3() const noexcept { return expr_slot<3, A3>::get(); }
};

template <class Op, class A0, class A1, class A2, class A3, class A4>
struct expr<Op, A0, A1, A2, A3, A4> : expr_slot<0, A0>, expr_slot<1, A1>, expr_slot<2, A2>, expr_slot<3, A3>, expr_slot<4, A4> {
    using op_type = Op;
    static constexpr sizetype arity = 5;
    constexpr expr() = default;
    constexpr expr(const A0& a0, const A1& a1, const A2& a2, const A3& a3, const A4& a4)
        noexcept(std::is_nothrow_copy_constructible_v<A0> && std::is_nothrow_copy_constructible_v<A1> &&
                 std::is_nothrow_copy_constructible_v<A2> && std::is_nothrow_copy_constructible_v<A3> &&
                 std::is_nothrow_copy_constructible_v<A4>)
        : expr_slot<0, A0>(a0), expr_slot<1, A1>(a1), expr_slot<2, A2>(a2), expr_slot<3, A3>(a3), expr_slot<4, A4>(a4) {}
    raze_always_inline constexpr decltype(auto) arg0() const noexcept { return expr_slot<0, A0>::get(); }
    raze_always_inline constexpr decltype(auto) arg1() const noexcept { return expr_slot<1, A1>::get(); }
    raze_always_inline constexpr decltype(auto) arg2() const noexcept { return expr_slot<2, A2>::get(); }
    raze_always_inline constexpr decltype(auto) arg3() const noexcept { return expr_slot<3, A3>::get(); }
    raze_always_inline constexpr decltype(auto) arg4() const noexcept { return expr_slot<4, A4>::get(); }
};

template <class T>
struct is_expr : std::false_type {};

template <class Op, class... Args>
struct is_expr<expr<Op, Args...>> : std::true_type {};

template <class T>
constexpr inline bool is_expr_v = is_expr<std::remove_cvref_t<T>>::value;

template <class Op, class... Args>
raze_nodiscard raze_always_inline constexpr auto make_expr(Args&&... args)
    noexcept(noexcept(expr<Op, std::unwrap_ref_decay_t<Args>...>(std::forward<Args>(args)...)))
{
    return expr<Op, std::unwrap_ref_decay_t<Args>...>(std::forward<Args>(args)...);
}

template <class T>
concept expr_node = is_placeholder_v<T> || is_expr_v<T>;

template <class... Ts>
constexpr inline bool any_expr_node_v = (expr_node<Ts> || ...);

} // namespace raze::meta

