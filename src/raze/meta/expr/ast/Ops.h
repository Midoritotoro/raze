#pragma once

#include <raze/Types.h>

namespace raze::meta::expr_ops {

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
struct add_sat_op {};
struct sub_sat_op {};
struct mul_sat_op {};
struct div_sat_op {};
struct neg_sat_op {};
struct abs_sat_op {};
struct fma_sat_op {};
struct fms_sat_op {};
struct shl_sat_op {};
struct sin_op {};
struct cos_op {};
struct tan_op {};
struct cot_op {};
struct sinpi_op {};
struct cospi_op {};
struct tanpi_op {};
struct sinc_op {};
struct deg2rad_op {};
struct rad2deg_op {};
struct asin_op {};
struct acos_op {};
struct atan_op {};
struct atan2_op {};
struct exp_op {};
struct exp2_op {};
struct exp10_op {};
struct expm1_op {};
struct log_op {};
struct log2_op {};
struct log10_op {};
struct log1p_op {};
struct log1pmx_op {};
struct sqrt1pm1_op {};
struct sinh_op {};
struct cosh_op {};
struct tanh_op {};
struct asinh_op {};
struct acosh_op {};
struct atanh_op {};
struct cbrt_op {};
struct pow_op {};
struct powm1_op {};
struct hypot_op {};
struct erf_op {};
struct erfc_op {};
struct lgamma_op {};
struct tgamma_op {};
struct sinc_pi_op {};
struct fmod_op {};
struct remainder_op {};
struct fdim_op {};
struct lerp_op {};
struct midpoint_op {};
struct sign_op {};
struct ldexp_op {};
struct logb_op {};
struct ilogb_op {};
struct fract_op {};
struct nextafter_op {};
struct ipow_op {};

template <long long N>
struct pow_n_op { static constexpr long long exponent = N; };

template <class BaseOp>
struct fast_math_op { using base_op = BaseOp; };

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

} // namespace raze::meta::expr_ops

