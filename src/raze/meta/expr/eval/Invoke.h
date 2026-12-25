#ifndef RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_INVOKE_H_
#define RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_INVOKE_H_
#include <src/raze/meta/expr/eval/Resolve.h>

__RAZE_META_NAMESPACE_BEGIN

namespace expr_detail {

template <class Op, class... Args>
raze_always_inline auto invoke_unmasked(Op, const Args&... args) noexcept {
    if constexpr (std::same_as<Op, expr_ops::shl_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shl(a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<Op, expr_ops::shl_sat_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shl[vx::saturated](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<Op, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shr(a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_not_op>) {
        auto&& [a] = std::tie(args...);
        if constexpr (vx::vla_mask_type<std::remove_cvref_t<decltype(a)>>)
            return vx::bit_not(a);
        else
            return !a;
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_and_op>) {
        auto&& [a, b] = std::tie(args...);
        using A = std::remove_cvref_t<decltype(a)>;
        using B = std::remove_cvref_t<decltype(b)>;
        if constexpr (vx::vla_mask_type<A> && vx::vla_mask_type<B>) return vx::bit_and(a, b);
        else if constexpr (vx::vla_mask_type<A>) {
            using ElemA = std::conditional_t<std::is_void_v<vx::vla_value_type_t<A>>, u8, vx::vla_value_type_t<A>>;
            return b ? a : vx::mask_broadcast_<vx::target_isa(), 0, A, ElemA>(vx::arch_tag<vx::target_isa()>, false);
        }
        else if constexpr (vx::vla_mask_type<B>) {
            using ElemB = std::conditional_t<std::is_void_v<vx::vla_value_type_t<B>>, u8, vx::vla_value_type_t<B>>;
            return a ? b : vx::mask_broadcast_<vx::target_isa(), 0, B, ElemB>(vx::arch_tag<vx::target_isa()>, false);
        }
        else if constexpr (vx::simd_mask_type<A> && vx::simd_mask_type<B>) return a && b;
        else if constexpr (vx::simd_mask_type<A>) return b ? a : A{};
        else return a ? b : B{};
    }
    else if constexpr (std::same_as<Op, expr_ops::logical_or_op>) {
        auto&& [a, b] = std::tie(args...);
        using A = std::remove_cvref_t<decltype(a)>;
        using B = std::remove_cvref_t<decltype(b)>;
        if constexpr (vx::vla_mask_type<A> && vx::vla_mask_type<B>) return vx::bit_or(a, b);
        else if constexpr (vx::vla_mask_type<A>) {
            using ElemA = std::conditional_t<std::is_void_v<vx::vla_value_type_t<A>>, u8, vx::vla_value_type_t<A>>;
            return b ? vx::mask_broadcast_<vx::target_isa(), 0, A, ElemA>(vx::arch_tag<vx::target_isa()>, true) : a;
        }
        else if constexpr (vx::vla_mask_type<B>) {
            using ElemB = std::conditional_t<std::is_void_v<vx::vla_value_type_t<B>>, u8, vx::vla_value_type_t<B>>;
            return a ? vx::mask_broadcast_<vx::target_isa(), 0, B, ElemB>(vx::arch_tag<vx::target_isa()>, true) : b;
        }
        else if constexpr (vx::simd_mask_type<A> && vx::simd_mask_type<B>) return a || b;
        else if constexpr (vx::simd_mask_type<A>) return b ? A(true) : a;
        else return a ? B(true) : b;
    }
    else if constexpr (std::same_as<Op, expr_ops::slide_left_merge_op>) {
        using V = first_simd_or_mask_t<Args...>;
        auto&& [a, b, sh] = std::tie(args...);
        return vx::slide_left_merge(broadcast_if_scalar<V>(a), broadcast_if_scalar<V>(b), sh);
    }
    else if constexpr (std::same_as<Op, expr_ops::slide_right_merge_op>) {
        using V = first_simd_or_mask_t<Args...>;
        auto&& [a, b, sh] = std::tie(args...);
        return vx::slide_right_merge(broadcast_if_scalar<V>(a), broadcast_if_scalar<V>(b), sh);
    }
    else if constexpr (std::same_as<Op, expr_ops::select_op>) {
        auto&& [m, a, b] = std::tie(args...);
        using V = first_simd_or_mask_t<decltype(a), decltype(b)>;
        if constexpr (!std::is_void_v<V>)
            return vx::select(m, broadcast_if_scalar<V>(a), broadcast_if_scalar<V>(b));
        else
            return vx::select(m, mask_or_scalar_broadcast(m, a), mask_or_scalar_broadcast(m, b));
    }
    else if constexpr (std::same_as<Op, expr_ops::selectz_op>) {
        auto&& [m, a] = std::tie(args...);
        return vx::select(m, mask_or_scalar_broadcast(m, a));
    }
    else if constexpr (is_ternarylogic_op<Op>::value) {
        using T = first_simd_or_mask_t<Args...>;
        return vx::ternarylogic(broadcast_if_scalar<T>(args)..., std::integral_constant<u8, Op::imm>{});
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
        if constexpr (vx::simd_mask_type<T> || vx::vla_mask_type<T>)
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
        return vx::bit_shl[m](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shl_sat_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shl[vx::saturated][m](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shr[m](a, static_cast<u32>(b));
    }
    else if constexpr (is_ternarylogic_op<BaseOp>::value) {
        using T = first_simd_or_mask_t<Args...>;
        return vx::ternarylogic[m](broadcast_if_scalar<T>(args)..., std::integral_constant<u8, BaseOp::imm>{});
    }
    else {
        return resolve_functor(BaseOp{})[m](args...);
    }
}

template <class RawT, class M, class Alt>
struct resolve_masked_src_type {
    using type = RawT;
};

template <class M, class Alt>
    requires (vx::simd_mask_type<M>)
struct resolve_masked_src_type<void, M, Alt> {
    using type = vx::simd<typename M::value_type, typename M::abi_type>;
};

template <class M, class Alt>
    requires (vx::vla_mask_type<M>)
struct resolve_masked_src_type<void, M, Alt> {
    using type = decltype(mask_or_scalar_broadcast(std::declval<const M&>(), std::declval<const Alt&>()));
};

template <class BaseOp, class M, class Alt, class... Args>
raze_always_inline auto invoke_masked_m(const M& m, const Alt& alt, const Args&... args) noexcept {
    using RawT = first_simd_or_mask_t<Args...>;
    using T = typename resolve_masked_src_type<RawT, M, Alt>::type;
    const auto& src = broadcast_if_scalar<T>(alt);

    if constexpr (std::same_as<BaseOp, expr_ops::shl_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shl[m][src](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shl_sat_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shl[vx::saturated][m][src](a, static_cast<u32>(b));
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::shr_op>) {
        auto&& [a, b] = std::tie(args...);
        return vx::bit_shr[m][src](a, static_cast<u32>(b));
    }
    else if constexpr (is_ternarylogic_op<BaseOp>::value) {
        return vx::ternarylogic[m][src](
            broadcast_if_scalar<T>(args)..., std::integral_constant<u8, BaseOp::imm>{});
    }
    else if constexpr (std::same_as<BaseOp, expr_ops::clamp_op>) {
        return math::clamp[m][src](broadcast_if_scalar<T>(args)...);
    }
    else {
        return resolve_functor(BaseOp{})[m][src](args...);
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
                if constexpr (vx::simd_mask_type<A0> || vx::vla_mask_or_pred_type<A0> || std::same_as<std::remove_cvref_t<A0>, bool>)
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

template <class Op>
consteval bool is_pred_maskable_op() noexcept {
    return !std::same_as<Op, expr_ops::logical_not_op> &&
           !std::same_as<Op, expr_ops::logical_and_op> &&
           !std::same_as<Op, expr_ops::logical_or_op> &&
           !std::same_as<Op, expr_ops::slide_left_merge_op> &&
           !std::same_as<Op, expr_ops::slide_right_merge_op> &&
           !std::same_as<Op, expr_ops::select_op> &&
           !std::same_as<Op, expr_ops::selectz_op>;
}

template <class Pg, class Op, class... Args>
raze_always_inline auto dispatch_eval_pred(const Pg& pg, Op, const Args&... args) noexcept {
    if constexpr (is_masked_op<Op>::value) {
        return dispatch_eval(Op{}, args...);
    }
    else if constexpr (is_pred_maskable_op<Op>() && requires { invoke_masked_z<Op>(pg, args...); }) {
        return invoke_masked_z<Op>(pg, args...);
    }
    else {
        return invoke_unmasked(Op{}, args...);
    }
}

} // namespace expr_detail

__RAZE_META_NAMESPACE_END
#endif
