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

template <class Op>
raze_always_inline constexpr decltype(auto) resolve_functor() noexcept {
    if constexpr (std::same_as<Op, expr_ops::neg_op>)               return (neg);
    else if constexpr (std::same_as<Op, expr_ops::add_op>)          return (add);
    else if constexpr (std::same_as<Op, expr_ops::sub_op>)          return (sub);
    else if constexpr (std::same_as<Op, expr_ops::mul_op>)          return (mul);
    else if constexpr (std::same_as<Op, expr_ops::div_op>)          return (div);
    else if constexpr (std::same_as<Op, expr_ops::rem_op>)          return (rem);
    else if constexpr (std::same_as<Op, expr_ops::vmin_op>)         return (vmin);
    else if constexpr (std::same_as<Op, expr_ops::vmax_op>)         return (vmax);
    else if constexpr (std::same_as<Op, expr_ops::clamp_op>)        return (clamp);
    else if constexpr (std::same_as<Op, expr_ops::copysign_op>)     return (copysign);
    else if constexpr (std::same_as<Op, expr_ops::sqrt_op>)         return (sqrt);
    else if constexpr (std::same_as<Op, expr_ops::floor_op>)        return (floor);
    else if constexpr (std::same_as<Op, expr_ops::ceil_op>)         return (ceil);
    else if constexpr (std::same_as<Op, expr_ops::trunc_op>)        return (trunc);
    else if constexpr (std::same_as<Op, expr_ops::round_op>)        return (round);
    else if constexpr (std::same_as<Op, expr_ops::nearest_op>)      return (nearest);
    else if constexpr (is_rcp_op<Op>::value) {
        if constexpr (Op::is_raw) return (rcp[raw]);
        else                      return (rcp);
    }
    else if constexpr (is_rsqrt_op<Op>::value) {
        if constexpr (Op::is_raw) return (rsqrt[raw]);
        else                      return (rsqrt);
    }
    else if constexpr (is_convert_op<Op>::value) {
        using To = typename Op::target_type;
        if constexpr (Op::is_saturated && Op::is_ignore_unsupported)
            return (convert<To>[saturated, ignore_unsupported]);
        else if constexpr (Op::is_saturated)
            return (convert<To>[saturated]);
        else if constexpr (Op::is_ignore_unsupported)
            return (convert<To>[ignore_unsupported]);
        else
            return (convert<To>);
    }
    else if constexpr (std::same_as<Op, expr_ops::abs_op>)          return (math::abs);
    else if constexpr (std::same_as<Op, expr_ops::fma_op>)          return (math::fma);
    else if constexpr (std::same_as<Op, expr_ops::fms_op>)          return (math::fms);
    else if constexpr (std::same_as<Op, expr_ops::fnma_op>)         return (math::fnma);
    else if constexpr (std::same_as<Op, expr_ops::fnms_op>)         return (math::fnms);
    else if constexpr (std::same_as<Op, expr_ops::sin_op>)          return (math::sin);
    else if constexpr (std::same_as<Op, expr_ops::cos_op>)          return (math::cos);
    else if constexpr (std::same_as<Op, expr_ops::bit_not_op>)      return (bit_not);
    else if constexpr (std::same_as<Op, expr_ops::bit_and_op>)      return (bit_and);
    else if constexpr (std::same_as<Op, expr_ops::bit_or_op>)       return (bit_or);
    else if constexpr (std::same_as<Op, expr_ops::bit_xor_op>)      return (bit_xor);
    else if constexpr (std::same_as<Op, expr_ops::bit_andnot_op>)   return (bit_andnot);
    else if constexpr (std::same_as<Op, expr_ops::bit_notand_op>)   return (bit_notand);
    else if constexpr (std::same_as<Op, expr_ops::eq_op>)           return (is_equal);
    else if constexpr (std::same_as<Op, expr_ops::neq_op>)          return (is_not_equal);
    else if constexpr (std::same_as<Op, expr_ops::lt_op>)           return (is_less);
    else if constexpr (std::same_as<Op, expr_ops::le_op>)           return (is_less_equal);
    else if constexpr (std::same_as<Op, expr_ops::gt_op>)           return (is_greater);
    else if constexpr (std::same_as<Op, expr_ops::ge_op>)           return (is_greater_equal);
    else if constexpr (std::same_as<Op, expr_ops::is_nan_op>)       return (is_nan);
    else if constexpr (std::same_as<Op, expr_ops::is_inf_op>)       return (is_inf);
    else if constexpr (std::same_as<Op, expr_ops::is_finite_op>)    return (is_finite);
    else if constexpr (std::same_as<Op, expr_ops::is_not_finite_op>)return (is_not_finite);
    else if constexpr (std::same_as<Op, expr_ops::is_normal_op>)    return (is_normal);
    else if constexpr (std::same_as<Op, expr_ops::is_subnormal_op>) return (is_subnormal);
    else if constexpr (std::same_as<Op, expr_ops::is_zero_op>)      return (is_zero);
    else if constexpr (std::same_as<Op, expr_ops::signbit_op>)      return (signbit);
    else if constexpr (std::same_as<Op, expr_ops::is_unordered_op>) return (is_unordered);
    else if constexpr (std::same_as<Op, expr_ops::select_identity_op>) return (select);
    else if constexpr (std::same_as<Op, expr_ops::reverse_op>)      return (reverse);
    else if constexpr (is_splat_op<Op>::value)                      return (splat<Op::index>);
    else if constexpr (std::same_as<Op, expr_ops::rotate_left_op>)  return (rotate_left);
    else if constexpr (std::same_as<Op, expr_ops::rotate_right_op>) return (rotate_right);
    else if constexpr (std::same_as<Op, expr_ops::slide_left_op>)   return (slide_left);
    else if constexpr (std::same_as<Op, expr_ops::slide_right_op>)  return (slide_right);
    else if constexpr (std::same_as<Op, expr_ops::slide_left_merge_op>)  return (slide_left_merge);
    else if constexpr (std::same_as<Op, expr_ops::slide_right_merge_op>) return (slide_right_merge);
    else if constexpr (std::same_as<Op, expr_ops::swap_adjacent_op>)     return (swap_adjacent);
    else if constexpr (std::same_as<Op, expr_ops::shuffle_op>)           return (shuffle);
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
            return resolve_functor<Op>()(broadcast_if_scalar<T>(a), broadcast_if_scalar<T>(b));
        else
            return resolve_functor<Op>()(a, b);
    }
    else {
        return resolve_functor<Op>()(args...);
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
        return resolve_functor<BaseOp>()[m](args...);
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
        return resolve_functor<BaseOp>()[m, src](args...);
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