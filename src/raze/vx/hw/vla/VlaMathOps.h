#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_VLA_VLAMATHOPS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_VLA_VLAMATHOPS_H_
#include <src/raze/vx/hw/vla/VlaOps.h>
#include <cmath>

__RAZE_VX_NAMESPACE_BEGIN

enum class vla_fp_val_op : u8 { ceil, floor, trunc, round, nearest, sqrt, rcp, rsqrt };
enum class vla_fp_pred_op : u8 { is_nan, is_inf, is_finite, is_not_finite, is_normal, is_subnormal, is_zero, sign_bit };
enum class vla_fma_kind : u8 { fma, fms, fnma, fnms };
enum class vla_trig_kind : u8 { sin, cos, tan };

template <vla_fp_val_op Op, bool Raw = false, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_fp_val_impl(Vec x) noexcept {
    using Norm = vla_value_type_t<Vec>;
    [[maybe_unused]] constexpr bool is_f32 = std::is_same_v<Norm, f32>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (Op == vla_fp_val_op::ceil) {
        if constexpr (is_f32) return svrintp_f32_x(pg, x);
        else                  return svrintp_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::floor) {
        if constexpr (is_f32) return svrintm_f32_x(pg, x);
        else                  return svrintm_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::trunc) {
        if constexpr (is_f32) return svrintz_f32_x(pg, x);
        else                  return svrintz_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::round) {
        if constexpr (is_f32) return svrinta_f32_x(pg, x);
        else                  return svrinta_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::nearest) {
        if constexpr (is_f32) return svrintn_f32_x(pg, x);
        else                  return svrintn_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::sqrt) {
        if constexpr (is_f32) return svsqrt_f32_x(pg, x);
        else                  return svsqrt_f64_x(pg, x);
    }
    else if constexpr (Op == vla_fp_val_op::rcp) {
        if constexpr (Raw) {
            if constexpr (is_f32) {
                const svfloat32_t e = svrecpe_f32(x);
                return svmul_f32_x(pg, e, svrecps_f32(x, e));
            }
            else {
                const svfloat64_t e = svrecpe_f64(x);
                return svmul_f64_x(pg, e, svrecps_f64(x, e));
            }
        }
        else {
            if constexpr (is_f32) return svdivr_n_f32_x(pg, x, 1.0f);
            else                  return svdivr_n_f64_x(pg, x, 1.0);
        }
    }
    else {
        if constexpr (Raw) {
            if constexpr (is_f32) {
                const svfloat32_t e = svrsqrte_f32(x);
                return svmul_f32_x(pg, e, svrsqrts_f32(svmul_f32_x(pg, e, e), x));
            }
            else {
                const svfloat64_t e = svrsqrte_f64(x);
                return svmul_f64_x(pg, e, svrsqrts_f64(svmul_f64_x(pg, e, e), x));
            }
        }
        else {
            if constexpr (is_f32) return svdivr_n_f32_x(pg, svsqrt_f32_x(pg, x), 1.0f);
            else                  return svdivr_n_f64_x(pg, svsqrt_f64_x(pg, x), 1.0);
        }
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    auto round_rm = [&]<unsigned int Rm>() raze_always_inline_lambda -> Vec {
        if constexpr (is_f32) {
            const vbool32_t in_range = __riscv_vmflt_vf_f32m1_b32(__riscv_vfabs_v_f32m1(x, vl), 8388608.0f, vl);
            const vint32m1_t iv = __riscv_vfcvt_x_f_v_i32m1_rm(x, Rm, vl);
            const vfloat32m1_t rf = __riscv_vfsgnj_vv_f32m1(__riscv_vfcvt_f_x_v_f32m1(iv, vl), x, vl);
            return __riscv_vmerge_vvm_f32m1(x, rf, in_range, vl);
        }
        else {
            const vbool64_t in_range = __riscv_vmflt_vf_f64m1_b64(__riscv_vfabs_v_f64m1(x, vl), 4503599627370496.0, vl);
            const vint64m1_t iv = __riscv_vfcvt_x_f_v_i64m1_rm(x, Rm, vl);
            const vfloat64m1_t rd = __riscv_vfsgnj_vv_f64m1(__riscv_vfcvt_f_x_v_f64m1(iv, vl), x, vl);
            return __riscv_vmerge_vvm_f64m1(x, rd, in_range, vl);
        }
    };
    if constexpr (Op == vla_fp_val_op::ceil)         return round_rm.template operator()<__RISCV_FRM_RUP>();
    else if constexpr (Op == vla_fp_val_op::floor)   return round_rm.template operator()<__RISCV_FRM_RDN>();
    else if constexpr (Op == vla_fp_val_op::trunc)   return round_rm.template operator()<__RISCV_FRM_RTZ>();
    else if constexpr (Op == vla_fp_val_op::round)   return round_rm.template operator()<__RISCV_FRM_RMM>();
    else if constexpr (Op == vla_fp_val_op::nearest) return round_rm.template operator()<__RISCV_FRM_RNE>();
    else if constexpr (Op == vla_fp_val_op::sqrt) {
        if constexpr (is_f32) return __riscv_vfsqrt_v_f32m1(x, vl);
        else                  return __riscv_vfsqrt_v_f64m1(x, vl);
    }
    else if constexpr (Op == vla_fp_val_op::rcp) {
        if constexpr (Raw) {
            if constexpr (is_f32) {
                const vfloat32m1_t e = __riscv_vfrec7_v_f32m1(x, vl);
                const vfloat32m1_t two = __riscv_vfmv_v_f_f32m1(2.0f, vl);
                const vfloat32m1_t refined = __riscv_vfmul_vv_f32m1(e, __riscv_vfnmsac_vv_f32m1(two, x, e, vl), vl);
                const vuint32m1_t cls = __riscv_vfclass_v_u32m1(x, vl);
                const vbool32_t special = __riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(cls, 0x399u, vl), 0u, vl);
                return __riscv_vmerge_vvm_f32m1(refined, e, special, vl);
            }
            else {
                const vfloat64m1_t e = __riscv_vfrec7_v_f64m1(x, vl);
                const vfloat64m1_t two = __riscv_vfmv_v_f_f64m1(2.0, vl);
                const vfloat64m1_t refined = __riscv_vfmul_vv_f64m1(e, __riscv_vfnmsac_vv_f64m1(two, x, e, vl), vl);
                const vuint64m1_t cls = __riscv_vfclass_v_u64m1(x, vl);
                const vbool64_t special = __riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(cls, 0x399ull, vl), 0ull, vl);
                return __riscv_vmerge_vvm_f64m1(refined, e, special, vl);
            }
        }
        else {
            if constexpr (is_f32) return __riscv_vfrdiv_vf_f32m1(x, 1.0f, vl);
            else                  return __riscv_vfrdiv_vf_f64m1(x, 1.0, vl);
        }
    }
    else {
        if constexpr (Raw) {
            if constexpr (is_f32) {
                const vfloat32m1_t e = __riscv_vfrsqrt7_v_f32m1(x, vl);
                const vfloat32m1_t half_x = __riscv_vfmul_vf_f32m1(x, 0.5f, vl);
                const vfloat32m1_t ee = __riscv_vfmul_vv_f32m1(e, e, vl);
                const vfloat32m1_t refined = __riscv_vfmul_vv_f32m1(e, __riscv_vfnmsac_vv_f32m1(__riscv_vfmv_v_f_f32m1(1.5f, vl), half_x, ee, vl), vl);
                const vuint32m1_t cls = __riscv_vfclass_v_u32m1(x, vl);
                const vbool32_t special = __riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(cls, 0x39Fu, vl), 0u, vl);
                return __riscv_vmerge_vvm_f32m1(refined, e, special, vl);
            }
            else {
                const vfloat64m1_t e = __riscv_vfrsqrt7_v_f64m1(x, vl);
                const vfloat64m1_t half_x = __riscv_vfmul_vf_f64m1(x, 0.5, vl);
                const vfloat64m1_t ee = __riscv_vfmul_vv_f64m1(e, e, vl);
                const vfloat64m1_t refined = __riscv_vfmul_vv_f64m1(e, __riscv_vfnmsac_vv_f64m1(__riscv_vfmv_v_f_f64m1(1.5, vl), half_x, ee, vl), vl);
                const vuint64m1_t cls = __riscv_vfclass_v_u64m1(x, vl);
                const vbool64_t special = __riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(cls, 0x39Full, vl), 0ull, vl);
                return __riscv_vmerge_vvm_f64m1(refined, e, special, vl);
            }
        }
        else {
            if constexpr (is_f32) return __riscv_vfrdiv_vf_f32m1(__riscv_vfsqrt_v_f32m1(x, vl), 1.0f, vl);
            else                  return __riscv_vfrdiv_vf_f64m1(__riscv_vfsqrt_v_f64m1(x, vl), 1.0, vl);
        }
    }
#else
    return x;
#endif
}

template <vla_fp_val_op Op, bool Raw, class Options, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_apply_fp_val(const auto& opts, Vec x) noexcept {
    using Norm = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    const Vec r = vla_fp_val_impl<Op, Raw>(x);
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <vla_fp_pred_op Op, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_fp_pred_impl(Vec x) noexcept {
    using Norm = vla_value_type_t<Vec>;
    [[maybe_unused]] constexpr bool is_f32 = std::is_same_v<Norm, f32>;
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (Op == vla_fp_pred_op::is_nan) {
        if constexpr (is_f32) return svcmpne_f32(pg, x, x);
        else                  return svcmpne_f64(pg, x, x);
    }
    else if constexpr (Op == vla_fp_pred_op::is_inf) {
        if constexpr (is_f32) return svcmpeq_n_u32(pg, svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1), 0xFF000000u);
        else                  return svcmpeq_n_u64(pg, svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1), 0xFFE0000000000000ull);
    }
    else if constexpr (Op == vla_fp_pred_op::is_finite) {
        if constexpr (is_f32) return svcmplt_n_u32(pg, svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1), 0xFF000000u);
        else                  return svcmplt_n_u64(pg, svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1), 0xFFE0000000000000ull);
    }
    else if constexpr (Op == vla_fp_pred_op::is_not_finite) {
        if constexpr (is_f32) return svcmpge_n_u32(pg, svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1), 0xFF000000u);
        else                  return svcmpge_n_u64(pg, svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1), 0xFFE0000000000000ull);
    }
    else if constexpr (Op == vla_fp_pred_op::is_normal) {
        if constexpr (is_f32) {
            const svuint32_t shifted = svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1);
            return svcmpge_n_u32(pg, svadd_n_u32_x(pg, shifted, 0x01000000u), 0x02000000u);
        }
        else {
            const svuint64_t shifted = svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1);
            return svcmpge_n_u64(pg, svadd_n_u64_x(pg, shifted, 0x0020000000000000ull), 0x0040000000000000ull);
        }
    }
    else if constexpr (Op == vla_fp_pred_op::is_subnormal) {
        if constexpr (is_f32) {
            const svuint32_t shifted = svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1);
            return svcmplt_n_u32(svcmpne_n_u32(pg, shifted, 0u), shifted, 0x01000000u);
        }
        else {
            const svuint64_t shifted = svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1);
            return svcmplt_n_u64(svcmpne_n_u64(pg, shifted, 0ull), shifted, 0x0020000000000000ull);
        }
    }
    else if constexpr (Op == vla_fp_pred_op::is_zero) {
        if constexpr (is_f32) return svcmpeq_n_u32(pg, svlsl_n_u32_x(pg, vla_reinterpret<u32>(x), 1), 0u);
        else                  return svcmpeq_n_u64(pg, svlsl_n_u64_x(pg, vla_reinterpret<u64>(x), 1), 0ull);
    }
    else {
        if constexpr (is_f32) return svcmplt_n_s32(pg, vla_reinterpret<i32>(x), 0);
        else                  return svcmplt_n_s64(pg, vla_reinterpret<i64>(x), 0);
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (Op == vla_fp_pred_op::is_nan) {
        if constexpr (is_f32) return __riscv_vmfne_vv_f32m1_b32(x, x, vl);
        else                  return __riscv_vmfne_vv_f64m1_b64(x, x, vl);
    }
    else if constexpr (Op == vla_fp_pred_op::sign_bit) {
        if constexpr (is_f32) return __riscv_vmslt_vx_i32m1_b32(vla_reinterpret<i32>(x), 0, vl);
        else                  return __riscv_vmslt_vx_i64m1_b64(vla_reinterpret<i64>(x), 0, vl);
    }
    else {
        constexpr unsigned cls_bits =
            (Op == vla_fp_pred_op::is_inf)        ? 0x081u :
            (Op == vla_fp_pred_op::is_finite)     ? 0x07Eu :
            (Op == vla_fp_pred_op::is_not_finite) ? 0x381u :
            (Op == vla_fp_pred_op::is_normal)     ? 0x042u :
            (Op == vla_fp_pred_op::is_subnormal)  ? 0x024u : 0x018u;
        if constexpr (is_f32) {
            const vuint32m1_t cls = __riscv_vfclass_v_u32m1(x, vl);
            return __riscv_vmsne_vx_u32m1_b32(__riscv_vand_vx_u32m1(cls, cls_bits, vl), 0u, vl);
        }
        else {
            const vuint64m1_t cls = __riscv_vfclass_v_u64m1(x, vl);
            return __riscv_vmsne_vx_u64m1_b64(__riscv_vand_vx_u64m1(cls, static_cast<u64>(cls_bits), vl), 0ull, vl);
        }
    }
#else
    (void)x; return false;
#endif
}

template <vla_fp_pred_op Op, class Options, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_apply_fp_pred(const auto& opts, Vec x) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    const auto r = vla_fp_pred_impl<Op>(x);
    if constexpr (options::complete_mask<Mask>) {
        static_assert(!Mask::has_alternative, "Not supported. ");
        const auto m = vla_to_raw_mask(opts[options::condition_key].mask());
        return vla_mask_and_impl(m, r);
    }
    return r;
}

template <vla_fma_kind K, class Options, vla_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_fma_impl(const auto& opts, Vec x, Vec y, Vec z) noexcept {
    using Norm = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    Vec r{};
    if constexpr (std::is_floating_point_v<Norm>) {
        constexpr bool is_f32 = std::is_same_v<Norm, f32>;
        (void)is_f32;
#if __RAZE_SVE_VLA_ACTIVE
        const svbool_t pg = vla_ptrue<Norm>();
        if constexpr (K == vla_fma_kind::fma) {
            if constexpr (is_f32) r = svmla_f32_x(pg, z, x, y);
            else                  r = svmla_f64_x(pg, z, x, y);
        }
        else if constexpr (K == vla_fma_kind::fms) {
            if constexpr (is_f32) r = svnmls_f32_x(pg, z, x, y);
            else                  r = svnmls_f64_x(pg, z, x, y);
        }
        else if constexpr (K == vla_fma_kind::fnma) {
            if constexpr (is_f32) r = svmls_f32_x(pg, z, x, y);
            else                  r = svmls_f64_x(pg, z, x, y);
        }
        else {
            if constexpr (is_f32) r = svnmad_f32_x(pg, x, y, z);
            else                  r = svnmad_f64_x(pg, x, y, z);
        }
#elif __RAZE_RVV_VLA_ACTIVE
        const size_t vl = vla_ptrue<Norm>();
        if constexpr (K == vla_fma_kind::fma) {
            if constexpr (is_f32) r = __riscv_vfmadd_vv_f32m1(x, y, z, vl);
            else                  r = __riscv_vfmadd_vv_f64m1(x, y, z, vl);
        }
        else if constexpr (K == vla_fma_kind::fms) {
            if constexpr (is_f32) r = __riscv_vfmsub_vv_f32m1(x, y, z, vl);
            else                  r = __riscv_vfmsub_vv_f64m1(x, y, z, vl);
        }
        else if constexpr (K == vla_fma_kind::fnma) {
            if constexpr (is_f32) r = __riscv_vfnmsub_vv_f32m1(x, y, z, vl);
            else                  r = __riscv_vfnmsub_vv_f64m1(x, y, z, vl);
        }
        else {
            if constexpr (is_f32) r = __riscv_vfnmadd_vv_f32m1(x, y, z, vl);
            else                  r = __riscv_vfnmadd_vv_f64m1(x, y, z, vl);
        }
#endif
    }
    else {
        const Vec prod = vla_bin_vv<vla_bin_kind::mul>(x, y);
        if constexpr (K == vla_fma_kind::fma)       r = vla_bin_vv<vla_bin_kind::add>(prod, z);
        else if constexpr (K == vla_fma_kind::fms)  r = vla_bin_vv<vla_bin_kind::sub>(prod, z);
        else if constexpr (K == vla_fma_kind::fnma) r = vla_bin_vv<vla_bin_kind::sub>(z, prod);
        else                                        r = vla_neg_v(vla_bin_vv<vla_bin_kind::add>(prod, z));
    }
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <class Options, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_copysign_impl(const auto& opts, Vec x, Vec y) noexcept {
    using Norm = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    Vec r{};
#if __RAZE_SVE_VLA_ACTIVE
    const svbool_t pg = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, f32>) {
        r = vla_reinterpret<f32>(svorr_u32_x(pg,
            svand_n_u32_x(pg, vla_reinterpret<u32>(x), 0x7FFFFFFFu),
            svand_n_u32_x(pg, vla_reinterpret<u32>(y), 0x80000000u)));
    }
    else {
        r = vla_reinterpret<f64>(svorr_u64_x(pg,
            svand_n_u64_x(pg, vla_reinterpret<u64>(x), 0x7FFFFFFFFFFFFFFFull),
            svand_n_u64_x(pg, vla_reinterpret<u64>(y), 0x8000000000000000ull)));
    }
#elif __RAZE_RVV_VLA_ACTIVE
    const size_t vl = vla_ptrue<Norm>();
    if constexpr (std::is_same_v<Norm, f32>) r = __riscv_vfsgnj_vv_f32m1(x, y, vl);
    else                                     r = __riscv_vfsgnj_vv_f64m1(x, y, vl);
#else
    (void)x; (void)y;
#endif
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

template <class Options, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline auto vla_is_unordered_impl(const auto& opts, Vec x, Vec y) noexcept {
    using Mask = options::fetch_t<options::condition_key, Options>;
    const auto r = vla_mask_or_impl(vla_fp_pred_impl<vla_fp_pred_op::is_nan>(x), vla_fp_pred_impl<vla_fp_pred_op::is_nan>(y));
    if constexpr (options::complete_mask<Mask>) {
        static_assert(!Mask::has_alternative, "Not supported. ");
        const auto m = vla_to_raw_mask(opts[options::condition_key].mask());
        return vla_mask_and_impl(m, r);
    }
    return r;
}

template <vla_trig_kind K, class Options, vla_fp_simd_type Vec>
raze_nodiscard raze_always_inline Vec vla_trig_apply(const auto& opts, Vec x) noexcept {
    using Norm = vla_value_type_t<Vec>;
    using Mask = options::fetch_t<options::condition_key, Options>;
    constexpr sizetype max_lanes = 256u / sizeof(Norm);
    const sizetype vl = vla_ptrue_cnt<Norm>();
    alignas(16) Norm buf[max_lanes]{};
    const sizetype n = vl <= max_lanes ? vl : max_lanes;
    vla_store_unmasked<true>(buf, x);
    for (sizetype i = 0; i < n; ++i) {
        if constexpr (K == vla_trig_kind::sin)      buf[i] = std::sin(buf[i]);
        else if constexpr (K == vla_trig_kind::cos) buf[i] = std::cos(buf[i]);
        else                                        buf[i] = std::tan(buf[i]);
    }
    const Vec r = vla_load_unmasked<Norm, true>(buf);
    if constexpr (options::complete_mask<Mask>) {
        const auto& condition = opts[options::condition_key];
        if constexpr (Mask::has_alternative)
            return vla_select_impl(condition.mask(), r, vla_reinterpret<Norm>(condition.alternative()));
        else
            return vla_selectz_impl(condition.mask(), r);
    }
    return r;
}

__RAZE_VX_NAMESPACE_END
#endif
