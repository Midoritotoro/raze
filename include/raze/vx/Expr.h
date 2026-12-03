#pragma once

#include <raze/Types.h>
#include <src/raze/compatibility/Compatibility.h>
#include <concepts>
#include <type_traits>
#include <utility>

namespace raze::vx {

template <sizetype Id>
struct placeholder {
    static constexpr sizetype index = Id;
};

template <class T>
struct is_placeholder : std::false_type {};

template <sizetype Id>
struct is_placeholder<placeholder<Id>> : std::true_type {};

template <class T>
constexpr inline bool is_placeholder_v = is_placeholder<std::remove_cvref_t<T>>::value;
template <sizetype Slot, class T,
    bool Empty = std::is_empty_v<T> && !std::is_final_v<T> && std::is_trivially_default_constructible_v<T>>
struct expr_slot {
    T _value;
    constexpr expr_slot() noexcept(std::is_nothrow_default_constructible_v<T>) = default;
    constexpr explicit expr_slot(const T& v) noexcept(std::is_nothrow_copy_constructible_v<T>) : _value(v) {}
    constexpr explicit expr_slot(T&& v) noexcept(std::is_nothrow_move_constructible_v<T>) : _value(std::move(v)) {}
    raze_always_inline constexpr const T& get() const noexcept { return _value; }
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

namespace expr_ops {
    struct neg_op {};
    struct add_op {};
    struct sub_op {};
    struct mul_op {};
    struct div_op {};
    struct rem_op {};
    struct vmin_op {};
    struct vmax_op {};
    struct clamp_op {};
    struct copysign_op {};
    struct sqrt_op {};
    struct floor_op {};
    struct ceil_op {};
    struct trunc_op {};
    struct round_op {};
    struct nearest_op {};

    template <bool IsRaw>
    struct rcp_op { static constexpr bool is_raw = IsRaw; };

    template <bool IsRaw>
    struct rsqrt_op { static constexpr bool is_raw = IsRaw; };

    template <class To, bool Saturated, bool IgnoreUnsupported>
    struct convert_op {
        using target_type = To;
        static constexpr bool is_saturated = Saturated;
        static constexpr bool is_ignore_unsupported = IgnoreUnsupported;
    };

    struct abs_op {};
    struct fma_op {};
    struct fms_op {};
    struct fnma_op {};
    struct fnms_op {};
    struct sin_op {};
    struct cos_op {};

    struct bit_not_op {};
    struct bit_and_op {};
    struct bit_or_op {};
    struct bit_xor_op {};
    struct bit_andnot_op {};
    struct bit_notand_op {};
    struct shl_op {};
    struct shr_op {};

    template <u8 Imm>
    struct ternarylogic_op { static constexpr u8 imm = Imm; };

    struct eq_op {};
    struct neq_op {};
    struct lt_op {};
    struct le_op {};
    struct gt_op {};
    struct ge_op {};
    struct is_nan_op {};
    struct is_inf_op {};
    struct is_finite_op {};
    struct is_not_finite_op {};
    struct is_normal_op {};
    struct is_subnormal_op {};
    struct is_zero_op {};
    struct signbit_op {};
    struct is_unordered_op {};

    struct logical_not_op {};
    struct logical_and_op {};
    struct logical_or_op {};

    struct select_op {};
    struct selectz_op {};
    struct select_identity_op {};

    struct reverse_op {};
    struct rotate_left_op {};
    struct rotate_right_op {};
    struct slide_left_op {};
    struct slide_right_op {};
    struct slide_left_merge_op {};
    struct slide_right_merge_op {};
    struct swap_adjacent_op {};
    struct shuffle_op {};

    template <sizetype Idx>
    struct splat_op { static constexpr sizetype index = Idx; };

    template <class BaseOp, bool HasAlt>
    struct masked_op {
        using base_op = BaseOp;
        static constexpr bool has_alternative = HasAlt;
    };
} // namespace expr_ops

template <class OpTag, class M>
struct lazy_masked_callable_z {
    M _mask;

    template <class... Args>
        requires (sizeof...(Args) >= 1 && sizeof...(Args) <= 3)
    raze_nodiscard raze_always_inline constexpr auto operator()(const Args&... args) const noexcept {
        return make_expr<expr_ops::masked_op<OpTag, false>>(_mask, args...);
    }
};

template <class OpTag, class A0, class A1>
struct lazy_masked_callable_m {
    A0 _0;
    A1 _1;

    template <class... Args>
        requires (sizeof...(Args) >= 1 && sizeof...(Args) <= 3)
    raze_nodiscard raze_always_inline constexpr auto operator()(const Args&... args) const noexcept {
        return make_expr<expr_ops::masked_op<OpTag, true>>(_0, _1, args...);
    }
};

template <class T>
concept expr_node = is_placeholder_v<T> || is_expr_v<T>;

template <class... Ts>
constexpr inline bool any_expr_node_v = (expr_node<Ts> || ...);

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

    raze_always_inline constexpr decltype(auto) orig() const noexcept { return expr_slot<0, OrigFn>::get(); }
    raze_always_inline constexpr decltype(auto) ast1() const noexcept { return expr_slot<1, UnaryAst>::get(); }
    raze_always_inline constexpr decltype(auto) ast2() const noexcept { return expr_slot<2, BinaryAst>::get(); }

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
        requires ((!(expr_node<std::remove_cvref_t<Args>> || ...)) &&
                  (!(requires { typename std::remove_cvref_t<Args>::abi_type; } || ...)) &&
                  std::invocable<const OrigFn&, Args...>)
    raze_always_inline constexpr decltype(auto) operator()(Args&&... args) const {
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

} // namespace raze::vx

#define RAZE_LAZY_UNARY_OP(TAG)                                                           \
    using expr_op = ::raze::vx::expr_ops::TAG;                                            \
    template <::raze::vx::expr_node E>                                                    \
    raze_nodiscard raze_always_inline constexpr auto operator()(const E& x) const noexcept {\
        return ::raze::vx::make_expr<expr_op>(x);                                         \
    }

#define RAZE_LAZY_BINARY_OP(TAG)                                                          \
    using expr_op = ::raze::vx::expr_ops::TAG;                                            \
    template <class A, class B>                                                           \
        requires (::raze::vx::any_expr_node_v<A, B> &&                                    \
                  !::raze::vx::simd_or_mask_type<A> && !::raze::vx::simd_or_mask_type<B>) \
    raze_nodiscard raze_always_inline constexpr auto operator()(                          \
        const A& x, const B& y) const noexcept                                            \
    {                                                                                     \
        return ::raze::vx::make_expr<expr_op>(x, y);                                      \
    }

#define RAZE_LAZY_TERNARY_OP(TAG)                                                         \
    using expr_op = ::raze::vx::expr_ops::TAG;                                            \
    template <class A, class B, class C>                                                  \
        requires (::raze::vx::any_expr_node_v<A, B, C> &&                                 \
                  !::raze::vx::simd_or_mask_type<A> &&                                    \
                  !::raze::vx::simd_or_mask_type<B> &&                                    \
                  !::raze::vx::simd_or_mask_type<C>)                                      \
    raze_nodiscard raze_always_inline constexpr auto operator()(                          \
        const A& x, const B& y, const C& z) const noexcept                                \
    {                                                                                     \
        return ::raze::vx::make_expr<expr_op>(x, y, z);                                   \
    }
