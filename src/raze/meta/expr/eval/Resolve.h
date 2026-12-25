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
#include <src/raze/math/Cot.h>
#include <src/raze/math/Asin.h>
#include <src/raze/math/Acos.h>
#include <src/raze/math/Atan.h>
#include <src/raze/math/Atan2.h>
#include <src/raze/math/Exp.h>
#include <src/raze/math/Exp2.h>
#include <src/raze/math/Exp10.h>
#include <src/raze/math/Expm1.h>
#include <src/raze/math/Log.h>
#include <src/raze/math/Log2.h>
#include <src/raze/math/Log10.h>
#include <src/raze/math/Log1p.h>
#include <src/raze/math/Sinh.h>
#include <src/raze/math/Cosh.h>
#include <src/raze/math/Tanh.h>
#include <src/raze/math/Asinh.h>
#include <src/raze/math/Acosh.h>
#include <src/raze/math/Atanh.h>
#include <src/raze/math/Cbrt.h>
#include <src/raze/math/Pow.h>
#include <src/raze/math/Hypot.h>
#include <src/raze/math/Erf.h>
#include <src/raze/math/Erfc.h>
#include <src/raze/math/Lgamma.h>
#include <src/raze/math/Tgamma.h>
#include <src/raze/math/SincPi.h>
#include <src/raze/math/Fmod.h>
#include <src/raze/math/Remainder.h>
#include <src/raze/math/Fdim.h>
#include <src/raze/math/Lerp.h>
#include <src/raze/math/Midpoint.h>
#include <src/raze/math/Sign.h>
#include <src/raze/math/SinPi.h>
#include <src/raze/math/CosPi.h>
#include <src/raze/math/TanPi.h>
#include <src/raze/math/Sinc.h>
#include <src/raze/math/Deg2Rad.h>
#include <src/raze/math/Rad2Deg.h>
#include <src/raze/math/Ldexp.h>
#include <src/raze/math/Logb.h>
#include <src/raze/math/Ilogb.h>
#include <src/raze/math/Fract.h>
#include <src/raze/math/Nextafter.h>
#include <src/raze/math/Powm1.h>
#include <src/raze/math/Log1pmx.h>
#include <src/raze/math/Sqrt1pm1.h>
#include <src/raze/math/Ipow.h>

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
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cot_op) noexcept { return (math::cot); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::asin_op) noexcept { return (math::asin); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::acos_op) noexcept { return (math::acos); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::atan_op) noexcept { return (math::atan); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::atan2_op) noexcept { return (math::atan2); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::exp_op) noexcept { return (math::exp); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::exp2_op) noexcept { return (math::exp2); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::exp10_op) noexcept { return (math::exp10); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::expm1_op) noexcept { return (math::expm1); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::log_op) noexcept { return (math::log); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::log2_op) noexcept { return (math::log2); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::log10_op) noexcept { return (math::log10); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::log1p_op) noexcept { return (math::log1p); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sinh_op) noexcept { return (math::sinh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cosh_op) noexcept { return (math::cosh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::tanh_op) noexcept { return (math::tanh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::asinh_op) noexcept { return (math::asinh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::acosh_op) noexcept { return (math::acosh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::atanh_op) noexcept { return (math::atanh); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cbrt_op) noexcept { return (math::cbrt); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::pow_op) noexcept { return (math::pow); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::hypot_op) noexcept { return (math::hypot); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::erf_op) noexcept { return (math::erf); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::erfc_op) noexcept { return (math::erfc); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::lgamma_op) noexcept { return (math::lgamma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::tgamma_op) noexcept { return (math::tgamma); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sinc_pi_op) noexcept { return (math::sinc_pi); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fmod_op) noexcept { return (math::fmod); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::remainder_op) noexcept { return (math::remainder); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fdim_op) noexcept { return (math::fdim); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::lerp_op) noexcept { return (math::lerp); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::midpoint_op) noexcept { return (math::midpoint); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sign_op) noexcept { return (math::sign); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sinpi_op) noexcept { return (math::sinpi); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::cospi_op) noexcept { return (math::cospi); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::tanpi_op) noexcept { return (math::tanpi); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sinc_op) noexcept { return (math::sinc); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::deg2rad_op) noexcept { return (math::deg2rad); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::rad2deg_op) noexcept { return (math::rad2deg); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ldexp_op) noexcept { return (math::ldexp); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::logb_op) noexcept { return (math::logb); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ilogb_op) noexcept { return (math::ilogb); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fract_op) noexcept { return (math::fract); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::nextafter_op) noexcept { return (math::nextafter); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::powm1_op) noexcept { return (math::powm1); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::log1pmx_op) noexcept { return (math::log1pmx); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sqrt1pm1_op) noexcept { return (math::sqrt1pm1); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::ipow_op) noexcept { return (math::ipow); }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::add_sat_op) noexcept { return vx::add[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::sub_sat_op) noexcept { return vx::sub[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::mul_sat_op) noexcept { return vx::mul[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::div_sat_op) noexcept { return vx::div[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::neg_sat_op) noexcept { return vx::neg[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::abs_sat_op) noexcept { return math::abs[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fma_sat_op) noexcept { return math::fma[vx::saturated]; }
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fms_sat_op) noexcept { return math::fms[vx::saturated]; }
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

template <long long N>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::pow_n_op<N>) noexcept {
    return (math::pow_n<N>);
}

template <class BaseOp>
raze_always_inline constexpr decltype(auto) resolve_functor(expr_ops::fast_math_op<BaseOp>) noexcept {
    return resolve_functor(BaseOp{})[math::fast];
}

} // namespace expr_detail

__RAZE_META_NAMESPACE_END
#endif
