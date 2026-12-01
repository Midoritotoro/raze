#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_VX_EVALEXPR_H_)
#    define RAZE_P10_VX_EVALEXPR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_VX_EVALEXPR_H_)
#    define RAZE_P20_VX_EVALEXPR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_VX_EVALEXPR_H_)
#    define RAZE_P30_VX_EVALEXPR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_VX_EVALEXPR_H_)
#    define RAZE_P40_VX_EVALEXPR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_VX_EVALEXPR_H_)
#  define RAZE_GUARD_VX_EVALEXPR_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <raze/vx/Simd.h>
#include <src/raze/vx/hw/Arithmetic.h>
#include <src/raze/vx/hw/Bitwise.h>
#include <src/raze/vx/hw/Compare.h>
#include <src/raze/vx/hw/Merge.h>
#include <src/raze/vx/hw/Shuffle.h>
#include <src/raze/math/Abs.h>
#include <src/raze/math/Fma.h>
#include <src/raze/math/Fms.h>
#include <src/raze/math/Fnma.h>
#include <src/raze/math/Fnms.h>
#include <src/raze/math/Sin.h>
#include <src/raze/math/Cos.h>

__RAZE_VX_NAMESPACE_BEGIN

#if defined(RAZE_TARGET_NAMESPACE)
using ::raze::vx::placeholder;
using ::raze::vx::expr;
using ::raze::vx::is_placeholder_v;
using ::raze::vx::is_expr_v;
using ::raze::vx::expr_node;
using ::raze::vx::any_expr_node_v;
using ::raze::vx::make_expr;
using ::raze::vx::placeholder;
using ::raze::vx::expr;
using ::raze::vx::is_placeholder_v;
using ::raze::vx::is_expr_v;
using ::raze::vx::expr_node;
using ::raze::vx::any_expr_node_v;
using ::raze::vx::make_expr;
using ::raze::vx::ast_pack;
using ::raze::vx::no_ast;
using ::raze::vx::is_ast_pack;
using ::raze::vx::make_ast_pack;
namespace expr_ops = ::raze::vx::expr_ops;
#endif

template <class Node, class... Vs>
raze_always_inline constexpr decltype(auto) eval_expr(const Node& node, const Vs&... vs) noexcept;

namespace expr_detail {

template <class... Ts>
struct first_simd_or_mask { using type = void; };

template <class Head, class... Tail>
struct first_simd_or_mask<Head, Tail...> {
private:
    using clean_t = std::remove_cvref_t<Head>;
public:
    using type = std::conditional_t<simd_or_mask_type<clean_t>, clean_t,
        typename first_simd_or_mask<Tail...>::type>;
};

template <class... Ts>
using first_simd_or_mask_t = typename first_simd_or_mask<Ts...>::type;

template <class V, class X>
raze_always_inline decltype(auto) broadcast_if_scalar(const X& x) noexcept {
    if constexpr (simd_or_mask_type<X>) return x;
    else if constexpr (simd_mask_type<V>) return V(static_cast<bool>(x));
    else return V(static_cast<typename V::value_type>(x));
}

template <class M, class X>
raze_always_inline decltype(auto) mask_or_scalar_broadcast(const M& m, const X& x) noexcept {
    if constexpr (simd_type<X>) return x;
    else {
        using V = simd<typename M::value_type, typename M::abi_type>;
        return V(static_cast<typename V::value_type>(x));
    }
}

template <class Op> struct is_rcp_op : std::false_type {};
template <bool R> struct is_rcp_op<expr_ops::rcp_op<R>> : std::true_type {};

template <class Op> struct is_rsqrt_op : std::false_type {};
template <bool R> struct is_rsqrt_op<expr_ops::rsqrt_op<R>> : std::true_type {};

template <class Op> struct is_convert_op : std::false_type {};
template <class To, bool S, bool I> struct is_convert_op<expr_ops::convert_op<To, S, I>> : std::true_type {};

template <class Op> struct is_splat_op : std::false_type {};
template <sizetype Idx> struct is_splat_op<expr_ops::splat_op<Idx>> : std::true_type {};

template <class Op> struct is_ternarylogic_op : std::false_type {};
template <u8 Imm> struct is_ternarylogic_op<expr_ops::ternarylogic_op<Imm>> : std::true_type {};

template <class Op> struct is_masked_op : std::false_type {};
template <class Base, bool HasAlt> struct is_masked_op<expr_ops::masked_op<Base, HasAlt>> : std::true_type {};

raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::neg_op) noexcept { return (neg); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::add_op) noexcept { return (add); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sub_op) noexcept { return (sub); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::mul_op) noexcept { return (mul); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::div_op) noexcept { return (div); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rem_op) noexcept { return (rem); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::vmin_op) noexcept { return (vmin); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::vmax_op) noexcept { return (vmax); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::clamp_op) noexcept { return (clamp); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::copysign_op) noexcept { return (copysign); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sqrt_op) noexcept { return (sqrt); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::floor_op) noexcept { return (floor); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ceil_op) noexcept { return (ceil); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::trunc_op) noexcept { return (trunc); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::round_op) noexcept { return (round); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::nearest_op) noexcept { return (nearest); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::abs_op) noexcept { return (math::abs); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fma_op) noexcept { return (math::fma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fms_op) noexcept { return (math::fms); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fnma_op) noexcept { return (math::fnma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fnms_op) noexcept { return (math::fnms); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sin_op) noexcept { return (math::sin); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cos_op) noexcept { return (math::cos); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_not_op) noexcept { return (bit_not); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_and_op) noexcept { return (bit_and); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_or_op) noexcept { return (bit_or); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_xor_op) noexcept { return (bit_xor); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_andnot_op) noexcept { return (bit_andnot); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_notand_op) noexcept { return (bit_notand); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::eq_op) noexcept { return (is_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::neq_op) noexcept { return (is_not_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::lt_op) noexcept { return (is_less); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::le_op) noexcept { return (is_less_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::gt_op) noexcept { return (is_greater); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ge_op) noexcept { return (is_greater_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_nan_op) noexcept { return (is_nan); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_inf_op) noexcept { return (is_inf); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_finite_op) noexcept { return (is_finite); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_not_finite_op) noexcept { return (is_not_finite); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_normal_op) noexcept { return (is_normal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_subnormal_op) noexcept { return (is_subnormal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_zero_op) noexcept { return (is_zero); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::signbit_op) noexcept { return (signbit); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_unordered_op) noexcept { return (is_unordered); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::select_identity_op) noexcept { return (select); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::reverse_op) noexcept { return (reverse); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rotate_left_op) noexcept { return (rotate_left); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rotate_right_op) noexcept { return (rotate_right); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_left_op) noexcept { return (slide_left); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_right_op) noexcept { return (slide_right); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_left_merge_op) noexcept { return (slide_left_merge); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_right_merge_op) noexcept { return (slide_right_merge); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::swap_adjacent_op) noexcept { return (swap_adjacent); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::shuffle_op) noexcept { return (shuffle); }

template <bool R>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rcp_op<R>) noexcept {
    if constexpr (R) return (rcp[raw]);
    else             return (rcp);
}

template <bool R>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rsqrt_op<R>) noexcept {
    if constexpr (R) return (rsqrt[raw]);
    else             return (rsqrt);
}

template <class To, bool S, bool I>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::convert_op<To, S, I>) noexcept {
    if constexpr (S && I) return (convert<To>[saturated, ignore_unsupported]);
    else if constexpr (S) return (convert<To>[saturated]);
    else if constexpr (I) return (convert<To>[ignore_unsupported]);
    else                  return (convert<To>);
}

template <sizetype Idx>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::splat_op<Idx>) noexcept {
    return (splat<Idx>);
}

template <class Op, class... Args>
raze_always_inline auto invoke_unmasked(Op, const Args&... args) noexcept {
    if constexpr (std::same_as<Op, expr_ops::shl_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shl(a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<Op, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shr(a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_not_op>) {
        auto&& [a] = std::tie(args...);
        return !a;
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_and_op>) {
        auto&& [a, b] = std::tie(args...);
        using A = std::remove_cvref_t<decltype(a)>;
        using B = std::remove_cvref_t<decltype(b)>;
        if constexpr (simd_mask_type<A> && simd_mask_type<B>) return a && b;
        else if constexpr (simd_mask_type<A>) return b ? a : A{};
        else return a ? b : B{};
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_or_op>) {
        auto&& [a, b] = std::tie(args...);
        using A = std::remove_cvref_t<decltype(a)>;
        using B = std::remove_cvref_t<decltype(b)>;
        if constexpr (simd_mask_type<A> && simd_mask_type<B>) return a || b;
        else if constexpr (simd_mask_type<A>) return b ? A(true) : a;
        else return a ? B(true) : b;
    }
    else if constexpr (std::same_as<Op, expr_ops::clamp_op>) {
        using V = first_simd_or_mask_t<Args...>;
        return clamp(broadcast_if_scalar<V>(args)...);
    }
    else if constexpr (std::same_as<Op, expr_ops::slide_left_merge_op>) {
        using V = first_simd_or_mask_t<Args...>;
        auto&& [a, b, sh] = std::tie(args...);
        return slide_left_merge(broadcast_if_scalar<V>(a), broadcast_if_scalar<V>(b), sh);
    }
    else if constexpr (std::same_as<Op, expr_ops::slide_right_merge_op>) {
        using V = first_simd_or_mask_t<Args...>;
        auto&& [a, b, sh] = std::tie(args...);
        return slide_right_merge(broadcast_if_scalar<V>(a), broadcast_if_scalar<V>(b), sh);
    }
    else if constexpr (std::same_as<Op, expr_ops::select_op>) {
        auto&& [m, a, b] = std::tie(args...);
        return select(m, mask_or_scalar_broadcast(m, a), mask_or_scalar_broadcast(m, b));
    }
    else if constexpr (std::same_as<Op, expr_ops::selectz_op>) {
        auto&& [m, a] = std::tie(args...);
        return select(m, mask_or_scalar_broadcast(m, a));
    }
    else if constexpr (is_ternarylogic_op<Op>::value) {
        using T = first_simd_or_mask_t<Args...>;
        return ternarylogic(broadcast_if_scalar<T>(args)..., std::integral_constant<u8, Op::imm>{});
    }
    else if constexpr (sizeof...(Args) == 2 &&
                       (std::same_as<Op, expr_ops::bit_and_op> ||
                        std::same_as<Op, expr_ops::bit_or_op> ||
                        std::same_as<Op, expr_ops::bit_xor_op> ||
                        std::same_as<Op, expr_ops::bit_andnot_op> ||
                        std::same_as<Op, expr_ops::bit_notand_op>))
    {
        auto&& [a, b] = std::tie(args...);
        using T = first_simd_or_mask_t<Args...>;
        if constexpr (simd_mask_type<T>)
            return resolve_functor(Op{})(broadcast_if_scalar<T>(a), broadcast_if_scalar<T>(b));
        else
            return resolve_functor(Op{})(a, b);
    }
    else {
        return resolve_functor(Op{})(args...);
    }
}

template <class BaseOp, class M, class... Args>
raze_always_inline auto invoke_masked_z(const M& m, const Args&... args) noexcept {
    if constexpr (std::same_as<BaseOp, expr_ops::shl_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shl[m](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shr[m](a, static_cast<u32>(b));
    }
    else if constexpr (is_ternarylogic_op<BaseOp>::value) {
        using T = first_simd_or_mask_t<Args...>;
        return ternarylogic[m](broadcast_if_scalar<T>(args)..., std::integral_constant<u8, BaseOp::imm>{});
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::clamp_op>) {
        using V = first_simd_or_mask_t<Args...>;
        return clamp[m](broadcast_if_scalar<V>(args)...);
    }
    else {
        return resolve_functor(BaseOp{})[m](args...);
    }
}

template <class BaseOp, class M, class Alt, class... Args>
raze_always_inline auto invoke_masked_m(const M& m, const Alt& alt, const Args&... args) noexcept {
    using V = simd<typename M::value_type, typename M::abi_type>;
    const auto& src = broadcast_if_scalar<V>(alt);

    if constexpr (std::same_as<BaseOp, expr_ops::shl_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shl[m, src](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return bit_shr[m, src](a, static_cast<u32>(b));
    }
    else if constexpr (is_ternarylogic_op<BaseOp>::value) {
        using T = first_simd_or_mask_t<Args...>;
        return ternarylogic[m, broadcast_if_scalar<T>(alt)](
            broadcast_if_scalar<T>(args)..., std::integral_constant<u8, BaseOp::imm>{});
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::clamp_op>) {
        return clamp[m, src](broadcast_if_scalar<V>(args)...);
    }
    else {
        return resolve_functor(BaseOp{})[m, src](args...);
    }
}

template <class Op, class... Args>
raze_always_inline auto dispatch_eval(Op, const Args&... args) noexcept {
    if constexpr (is_masked_op<Op>::value) {
        using BaseOp = typename Op::base_op;
        if constexpr (!Op::has_alternative) {
            return [] <class M, class... Rest> (const M& m, const Rest&... rest) raze_always_inline_lambda {
                return invoke_masked_z<BaseOp>(m, rest...);
            }(args...);
        } else {
            return [] <class A0, class A1, class... Rest> (const A0& a0, const A1& a1, const Rest&... rest) raze_always_inline_lambda {
                if constexpr (simd_mask_type<A0>)
                    return invoke_masked_m<BaseOp>(a0, a1, rest...);
                else
                    return invoke_masked_m<BaseOp>(a1, a0, rest...);
            }(args...);
        }
    }
    else {
        return invoke_unmasked(Op{}, args...);
    }
}

} // namespace expr_detail

template <class Node, class... Vs>
raze_always_inline constexpr decltype(auto) eval_expr(const Node& node, const Vs&... vs) noexcept {
    using Clean = std::remove_cvref_t<Node>;

    if constexpr (is_placeholder_v<Clean>) {
        return meta::nth_arg<Clean::index>(vs...);
    }
    else if constexpr (is_expr_v<Clean>) {
        using Op = typename Clean::op_type;
        if constexpr (Clean::arity == 1)
            return expr_detail::dispatch_eval(Op{}, __RAZE_VX_NS::eval_expr(node._0, vs...));
        else if constexpr (Clean::arity == 2)
            return expr_detail::dispatch_eval(Op{}, __RAZE_VX_NS::eval_expr(node._0, vs...), __RAZE_VX_NS::eval_expr(node._1, vs...));
        else if constexpr (Clean::arity == 3)
            return expr_detail::dispatch_eval(Op{}, __RAZE_VX_NS::eval_expr(node._0, vs...), __RAZE_VX_NS::eval_expr(node._1, vs...), __RAZE_VX_NS::eval_expr(node._2, vs...));
        else if constexpr (Clean::arity == 4)
            return expr_detail::dispatch_eval(Op{}, __RAZE_VX_NS::eval_expr(node._0, vs...), __RAZE_VX_NS::eval_expr(node._1, vs...), __RAZE_VX_NS::eval_expr(node._2, vs...), __RAZE_VX_NS::eval_expr(node._3, vs...));
        else
            return expr_detail::dispatch_eval(Op{}, __RAZE_VX_NS::eval_expr(node._0, vs...), __RAZE_VX_NS::eval_expr(node._1, vs...), __RAZE_VX_NS::eval_expr(node._2, vs...), __RAZE_VX_NS::eval_expr(node._3, vs...), __RAZE_VX_NS::eval_expr(node._4, vs...));
    }
    else {
        return node;  
    }
}
__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif