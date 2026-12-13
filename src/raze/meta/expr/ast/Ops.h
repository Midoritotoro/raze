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
struct sin_op {};
struct cos_op {};
struct tan_op {};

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

