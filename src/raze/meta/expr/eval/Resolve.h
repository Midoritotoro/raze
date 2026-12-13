#ifndef RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_RESOLVE_H_
#define RAZE_GUARD_SRC_RAZE_META_EXPR_EVAL_RESOLVE_H_
#include <raze/meta/Expr.h>
#include <raze/vx/Simd.h>
#include <src/raze/vx/hw/configurable/Elementwise.h>
#include <src/raze/vx/hw/Arithmetic.h>
#include <src/raze/vx/hw/Bitwise.h>
#include <src/raze/vx/hw/Compare.h>
#include <src/raze/vx/hw/Merge.h>
#include <src/raze/vx/hw/Shuffle.h>
#include <src/raze/math/Options.h>
#include <src/raze/math/Abs.h>
#include <src/raze/math/Sqrt.h>
#include <src/raze/math/Rsqrt.h>
#include <src/raze/math/Rcp.h>
#include <src/raze/math/CopySign.h>
#include <src/raze/math/Clamp.h>
#include <src/raze/math/Floor.h>
#include <src/raze/math/Ceil.h>
#include <src/raze/math/Trunc.h>
#include <src/raze/math/Round.h>
#include <src/raze/math/Nearest.h>
#include <src/raze/math/IsNan.h>
#include <src/raze/math/IsInf.h>
#include <src/raze/math/IsFinite.h>
#include <src/raze/math/IsNotFinite.h>
#include <src/raze/math/IsNormal.h>
#include <src/raze/math/IsSubnormal.h>
#include <src/raze/math/IsZero.h>
#include <src/raze/math/SignBit.h>
#include <src/raze/math/IsUnordered.h>
#include <src/raze/math/Fma.h>
#include <src/raze/math/Fms.h>
#include <src/raze/math/Fnma.h>
#include <src/raze/math/Fnms.h>
#include <src/raze/math/Sin.h>
#include <src/raze/math/Cos.h>
#include <src/raze/math/Tan.h>

__RAZE_META_NAMESPACE_BEGIN

#if defined(RAZE_TARGET_NAMESPACE)
using ::raze::meta::placeholder;
using ::raze::meta::expr;
using ::raze::meta::is_placeholder_v;
using ::raze::meta::is_expr_v;
using ::raze::meta::expr_node;
using ::raze::meta::any_expr_node_v;
using ::raze::meta::make_expr;
using ::raze::meta::ast_pack;
using ::raze::meta::no_ast;
using ::raze::meta::is_ast_pack;
using ::raze::meta::make_ast_pack;
namespace expr_ops = ::raze::meta::expr_ops;
#endif

namespace expr_detail {

template <class... Ts>
struct first_simd_or_mask { using type = void; };

template <class Head, class... Tail>
struct first_simd_or_mask<Head, Tail...> {
private:
    using clean_t = std::remove_cvref_t<Head>;
public:
    using type = std::conditional_t<vx::simd_or_mask_type<clean_t> || vx::vla_simd_or_mask_type<clean_t>, clean_t,
        typename first_simd_or_mask<Tail...>::type>;
};

template <class... Ts>
using first_simd_or_mask_t = typename first_simd_or_mask<Ts...>::type;

template <class V, class X>
raze_always_inline decltype(auto) broadcast_if_scalar(const X& x) noexcept {
    if constexpr (std::is_void_v<V> || vx::simd_or_mask_type<X> || vx::vla_simd_or_mask_type<X>) return x;
    else if constexpr (vx::vla_mask_type<V>) {
        using Elem = std::conditional_t<std::is_void_v<vx::vla_value_type_t<V>>, u8, vx::vla_value_type_t<V>>;
        return vx::mask_broadcast_<vx::target_isa(), 0, V, Elem>(vx::arch_tag<vx::target_isa()>, static_cast<bool>(x));
    }
    else if constexpr (vx::vla_simd_type<V>) {
        using Elem = vx::vla_value_type_t<V>;
        return vx::broadcast_<vx::target_isa(), V>(vx::arch_tag<vx::target_isa()>, static_cast<Elem>(x));
    }
    else if constexpr (vx::simd_mask_type<V>) return V(static_cast<bool>(x));
    else return V(static_cast<typename V::value_type>(x));
}

template <class M, class X>
raze_always_inline decltype(auto) mask_or_scalar_broadcast(const M&, const X& x) noexcept {
    if constexpr (std::same_as<std::remove_cvref_t<M>, bool> || vx::simd_type<X> || vx::vla_simd_type<X>) return x;
    else if constexpr (vx::vla_mask_type<M>) {
        using Elem = std::conditional_t<std::is_void_v<vx::vla_value_type_t<M>>, vx::vla_norm_t<X>, vx::vla_value_type_t<M>>;
        using RawV = vx::vla_raw_simd_t<Elem>;
        return vx::broadcast_<vx::target_isa(), RawV>(vx::arch_tag<vx::target_isa()>, static_cast<Elem>(x));
    }
    else {
        using V = vx::simd<typename M::value_type, typename M::abi_type>;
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

raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::neg_op) noexcept { return (vx::neg); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::add_op) noexcept { return (vx::add); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sub_op) noexcept { return (vx::sub); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::mul_op) noexcept { return (vx::mul); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::div_op) noexcept { return (vx::div); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rem_op) noexcept { return (vx::rem); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::vmin_op) noexcept { return (vx::vmin); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::vmax_op) noexcept { return (vx::vmax); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::clamp_op) noexcept { return (math::clamp); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::copysign_op) noexcept { return (math::copysign); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sqrt_op) noexcept { return (math::sqrt); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::floor_op) noexcept { return (math::floor); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ceil_op) noexcept { return (math::ceil); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::trunc_op) noexcept { return (math::trunc); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::round_op) noexcept { return (math::round); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::nearest_op) noexcept { return (math::nearest); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::abs_op) noexcept { return (math::abs); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fma_op) noexcept { return (math::fma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fms_op) noexcept { return (math::fms); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fnma_op) noexcept { return (math::fnma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fnms_op) noexcept { return (math::fnms); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sin_op) noexcept { return (math::sin); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cos_op) noexcept { return (math::cos); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::tan_op) noexcept { return (math::tan); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_not_op) noexcept { return (vx::bit_not); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_and_op) noexcept { return (vx::bit_and); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_or_op) noexcept { return (vx::bit_or); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_xor_op) noexcept { return (vx::bit_xor); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_andnot_op) noexcept { return (vx::bit_andnot); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::bit_notand_op) noexcept { return (vx::bit_notand); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::eq_op) noexcept { return (vx::is_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::neq_op) noexcept { return (vx::is_not_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::lt_op) noexcept { return (vx::is_less); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::le_op) noexcept { return (vx::is_less_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::gt_op) noexcept { return (vx::is_greater); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ge_op) noexcept { return (vx::is_greater_equal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_nan_op) noexcept { return (math::is_nan); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_inf_op) noexcept { return (math::is_inf); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_finite_op) noexcept { return (math::is_finite); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_not_finite_op) noexcept { return (math::is_not_finite); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_normal_op) noexcept { return (math::is_normal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_subnormal_op) noexcept { return (math::is_subnormal); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_zero_op) noexcept { return (math::is_zero); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::signbit_op) noexcept { return (math::signbit); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::is_unordered_op) noexcept { return (math::is_unordered); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::select_identity_op) noexcept { return (vx::select); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::reverse_op) noexcept { return (vx::reverse); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rotate_left_op) noexcept { return (vx::rotate_left); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rotate_right_op) noexcept { return (vx::rotate_right); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_left_op) noexcept { return (vx::slide_left); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_right_op) noexcept { return (vx::slide_right); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_left_merge_op) noexcept { return (vx::slide_left_merge); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::slide_right_merge_op) noexcept { return (vx::slide_right_merge); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::swap_adjacent_op) noexcept { return (vx::swap_adjacent); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::shuffle_op) noexcept { return (vx::shuffle); }

template <bool R>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rcp_op<R>) noexcept {
    if constexpr (R) return math::rcp[math::raw];
    else             return (math::rcp);
}

template <bool R>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rsqrt_op<R>) noexcept {
    if constexpr (R) return math::rsqrt[math::raw];
    else             return (math::rsqrt);
}

template <class To, bool S, bool I>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::convert_op<To, S, I>) noexcept {
    if constexpr (S && I) return vx::convert<To>[vx::saturated][vx::ignore_unsupported];
    else if constexpr (S) return vx::convert<To>[vx::saturated];
    else if constexpr (I) return vx::convert<To>[vx::ignore_unsupported];
    else                  return (vx::convert<To>);
}

template <sizetype Idx>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::splat_op<Idx>) noexcept {
    return (vx::splat<Idx>);
}

} // namespace expr_detail

__RAZE_META_NAMESPACE_END
#endif
