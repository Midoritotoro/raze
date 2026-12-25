#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MATH_MATH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_MATH_MATH_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/math/Math.h>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T> using svm_vec_t = std::conditional_t<sizeof(T) == 4, svfloat32_t, svfloat64_t>;
template <std::floating_point T> using svm_ivec_t = std::conditional_t<sizeof(T) == 4, svint32_t, svint64_t>;
template <std::floating_point T> using svm_uvec_t = std::conditional_t<sizeof(T) == 4, svuint32_t, svuint64_t>;
template <std::floating_point T> using svm_int_t = std::conditional_t<sizeof(T) == 4, i32, i64>;

template <std::floating_point T, class V> raze_always_inline svm_vec_t<T> svm_from(V x) noexcept {
    if constexpr (sizeof(T) == 4) return sve_f32(x);
    else return sve_f64(x);
}
template <std::floating_point T> raze_always_inline svbool_t svm_pg() noexcept {
    if constexpr (sizeof(T) == 4) return svptrue_b32();
    else return svptrue_b64();
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_dup(T v) noexcept {
    if constexpr (sizeof(T) == 4) return svdup_n_f32(v);
    else return svdup_n_f64(v);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_add(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svadd_f32_x(pg, a, b);
    else return svadd_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_sub(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svsub_f32_x(pg, a, b);
    else return svsub_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_mul(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svmul_f32_x(pg, a, b);
    else return svmul_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_div(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svdiv_f32_x(pg, a, b);
    else return svdiv_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_sqrt(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svsqrt_f32_x(pg, a);
    else return svsqrt_f64_x(pg, a);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_abs(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svabs_f32_x(pg, a);
    else return svabs_f64_x(pg, a);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_neg(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svneg_f32_x(pg, a);
    else return svneg_f64_x(pg, a);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_fma(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b, svm_vec_t<T> c) noexcept {
    if constexpr (sizeof(T) == 4) return svmla_f32_x(pg, c, a, b);
    else return svmla_f64_x(pg, c, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_fnma(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b, svm_vec_t<T> c) noexcept {
    if constexpr (sizeof(T) == 4) return svmls_f32_x(pg, c, a, b);
    else return svmls_f64_x(pg, c, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_fms(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b, svm_vec_t<T> c) noexcept {
    return svm_fma<T>(pg, a, b, svm_neg<T>(pg, c));
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_rint(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svrintn_f32_x(pg, a);
    else return svrintn_f64_x(pg, a);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_min(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svmin_f32_x(pg, a, b);
    else return svmin_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_max(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svmax_f32_x(pg, a, b);
    else return svmax_f64_x(pg, a, b);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_sel(svbool_t m, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svsel_f32(m, a, b);
    else return svsel_f64(m, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_clt(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svcmplt_f32(pg, a, b);
    else return svcmplt_f64(pg, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_cle(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svcmple_f32(pg, a, b);
    else return svcmple_f64(pg, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_cgt(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svcmpgt_f32(pg, a, b);
    else return svcmpgt_f64(pg, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_cge(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svcmpge_f32(pg, a, b);
    else return svcmpge_f64(pg, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_ceq(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> b) noexcept {
    if constexpr (sizeof(T) == 4) return svcmpeq_f32(pg, a, b);
    else return svcmpeq_f64(pg, a, b);
}
template <std::floating_point T> raze_always_inline svbool_t svm_is_nan(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svcmpuo_f32(pg, a, a);
    else return svcmpuo_f64(pg, a, a);
}
template <std::floating_point T> raze_always_inline svbool_t svm_is_inf(svbool_t pg, svm_vec_t<T> a) noexcept {
    return svm_ceq<T>(pg, svm_abs<T>(pg, a), svm_dup<T>(std::numeric_limits<T>::infinity()));
}
template <std::floating_point T> raze_always_inline svbool_t svm_is_nf(svbool_t pg, svm_vec_t<T> a) noexcept {
    return svorr_b_z(pg, svm_cge<T>(pg, svm_abs<T>(pg, a), svm_dup<T>(std::numeric_limits<T>::infinity())), svm_is_nan<T>(pg, a));
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_xor_sign(svbool_t pg, svm_vec_t<T> a, svm_uvec_t<T> s) noexcept {
    if constexpr (sizeof(T) == 4) return svreinterpret_f32_u32(sveor_u32_x(pg, svreinterpret_u32_f32(a), s));
    else return svreinterpret_f64_u64(sveor_u64_x(pg, svreinterpret_u64_f64(a), s));
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_or_sign(svbool_t pg, svm_vec_t<T> a, svm_vec_t<T> sgn) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto s = svand_n_u32_x(pg, svreinterpret_u32_f32(sgn), 0x80000000u);
        return svreinterpret_f32_u32(svorr_u32_x(pg, svreinterpret_u32_f32(a), s));
    }
    else {
        const auto s = svand_n_u64_x(pg, svreinterpret_u64_f64(sgn), 0x8000000000000000ull);
        return svreinterpret_f64_u64(svorr_u64_x(pg, svreinterpret_u64_f64(a), s));
    }
}
template <std::floating_point T> raze_always_inline svm_ivec_t<T> svm_cvt_to_i(svbool_t pg, svm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svcvt_s32_f32_x(pg, a);
    else return svcvt_s64_f64_x(pg, a);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_cvt_to_f(svbool_t pg, svm_ivec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return svcvt_f32_s32_x(pg, a);
    else return svcvt_f64_s64_x(pg, a);
}
// Native SVE FSCALE instruction!
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_ldexp(svbool_t pg, svm_vec_t<T> x, svm_ivec_t<T> k) noexcept {
    if constexpr (sizeof(T) == 4) return svscale_f32_x(pg, x, k);
    else return svscale_f64_x(pg, x, k);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_norm_pos(svbool_t pg, svm_vec_t<T> x, svm_ivec_t<T>& exp_out) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto is_sub = svcmplt_n_f32(pg, x, 1.17549435e-38f);
        const auto xs = svsel_f32(is_sub, svmul_n_f32_x(pg, x, 16777216.0f), x);
        const auto xb = svreinterpret_s32_f32(xs);
        const auto raw_e = svsub_n_s32_x(pg, svreinterpret_s32_u32(svlsr_n_u32_x(pg, svreinterpret_u32_s32(xb), 23)), 127);
        exp_out = svsel_s32(is_sub, svsub_n_s32_x(pg, raw_e, 24), raw_e);
        return svreinterpret_f32_s32(svorr_n_s32_x(pg, svand_n_s32_x(pg, xb, 0x007FFFFF), 0x3F800000));
    }
    else {
        const auto is_sub = svcmplt_n_f64(pg, x, 2.2250738585072014e-308);
        const auto xs = svsel_f64(is_sub, svmul_n_f64_x(pg, x, 18014398509481984.0), x);
        const auto xb = svreinterpret_s64_f64(xs);
        const auto raw_e = svsub_n_s64_x(pg, svreinterpret_s64_u64(svlsr_n_u64_x(pg, svreinterpret_u64_s64(xb), 52)), 1023);
        exp_out = svsel_s64(is_sub, svsub_n_s64_x(pg, raw_e, 54), raw_e);
        return svreinterpret_f64_s64(svorr_n_s64_x(pg, svand_n_s64_x(pg, xb, 0x000FFFFFFFFFFFFFLL), 0x3FF0000000000000LL));
    }
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_horner(svbool_t, svm_vec_t<T>, T c0) noexcept { return svm_dup<T>(c0); }
template <std::floating_point T, class ... Rest>
raze_always_inline svm_vec_t<T> svm_horner(svbool_t pg, svm_vec_t<T> x, T c0, Rest ... rest) noexcept {
    return svm_fma<T>(pg, svm_horner<T>(pg, x, rest...), x, svm_dup<T>(c0));
}
template <std::floating_point T, class Fn>
raze_always_inline svm_vec_t<T> svm_slow(svbool_t pg, svm_vec_t<T> x, svm_vec_t<T> r, svbool_t m, Fn fn) noexcept {
    if (svptest_any(pg, m)) [[unlikely]] {
        const sizetype vl = sizeof(T) == 4 ? static_cast<sizetype>(svcntw()) : static_cast<sizetype>(svcntd());
        constexpr sizetype max_stack = 256u / sizeof(T);
        auto run = [&](T* bx, T* br, T* fp) {
            const auto mu = svm_sel<T>(m, svm_dup<T>(T(1)), svm_dup<T>(T(0)));
            if constexpr (sizeof(T) == 4) { svst1_f32(pg, bx, x); svst1_f32(pg, br, r); svst1_f32(pg, fp, mu); }
            else { svst1_f64(pg, bx, x); svst1_f64(pg, br, r); svst1_f64(pg, fp, mu); }
            for (sizetype i = 0; i < vl; ++i) if (fp[i] != T(0)) br[i] = static_cast<T>(fn(bx[i]));
            if constexpr (sizeof(T) == 4) return svld1_f32(pg, br);
            else return svld1_f64(pg, br);
        };
        if (vl <= max_stack) {
            alignas(64) T bx[max_stack]{}, br[max_stack]{}, fp[max_stack]{};
            return run(bx, br, fp);
        }
        T* bx = static_cast<T*>(std::calloc(vl, sizeof(T)));
        T* br = static_cast<T*>(std::calloc(vl, sizeof(T)));
        T* fp = static_cast<T*>(std::calloc(vl, sizeof(T)));
        svm_vec_t<T> out = r;
        if (bx && br && fp) out = run(bx, br, fp);
        std::free(bx); std::free(br); std::free(fp);
        return out;
    }
    return r;
}
template <std::floating_point T, class Fn>
raze_always_inline svm_vec_t<T> svm_slow_bin(svbool_t pg, svm_vec_t<T> x, svm_vec_t<T> y, svm_vec_t<T> r, svbool_t m, Fn fn) noexcept {
    if (svptest_any(pg, m)) [[unlikely]] {
        const sizetype vl = sizeof(T) == 4 ? static_cast<sizetype>(svcntw()) : static_cast<sizetype>(svcntd());
        constexpr sizetype max_stack = 256u / sizeof(T);
        auto run = [&](T* bx, T* by, T* br, T* fp) {
            const auto mu = svm_sel<T>(m, svm_dup<T>(T(1)), svm_dup<T>(T(0)));
            if constexpr (sizeof(T) == 4) { svst1_f32(pg, bx, x); svst1_f32(pg, by, y); svst1_f32(pg, br, r); svst1_f32(pg, fp, mu); }
            else { svst1_f64(pg, bx, x); svst1_f64(pg, by, y); svst1_f64(pg, br, r); svst1_f64(pg, fp, mu); }
            for (sizetype i = 0; i < vl; ++i) if (fp[i] != T(0)) br[i] = static_cast<T>(fn(bx[i], by[i]));
            if constexpr (sizeof(T) == 4) return svld1_f32(pg, br);
            else return svld1_f64(pg, br);
        };
        if (vl <= max_stack) {
            alignas(64) T bx[max_stack]{}, by[max_stack]{}, br[max_stack]{}, fp[max_stack]{};
            return run(bx, by, br, fp);
        }
        T* bx = static_cast<T*>(std::calloc(vl, sizeof(T)));
        T* by = static_cast<T*>(std::calloc(vl, sizeof(T)));
        T* br = static_cast<T*>(std::calloc(vl, sizeof(T)));
        T* fp = static_cast<T*>(std::calloc(vl, sizeof(T)));
        svm_vec_t<T> out = r;
        if (bx && by && br && fp) out = run(bx, by, br, fp);
        std::free(bx); std::free(by); std::free(br); std::free(fp);
        return out;
    }
    return r;
}

template <std::floating_point T>
raze_always_inline void svm_sincos_reduced(svbool_t pg, svm_vec_t<T> r, svm_vec_t<T>& out_sr, svm_vec_t<T>& out_cr) noexcept {
    const auto r2 = svm_mul<T>(pg, r, r), r3 = svm_mul<T>(pg, r2, r);
    if constexpr (sizeof(T) == 4) {
        const auto sp = svm_horner<T>(pg, r2, -0x1.555556p-3f, 0x1.111112p-7f, -0x1.a01a02p-13f, 0x1.71de3ap-19f);
        const auto cp = svm_horner<T>(pg, r2, 0x1.555556p-5f, -0x1.6c16c2p-10f, 0x1.a01a02p-16f, -0x1.27e4fcp-22f);
        out_sr = svm_fma<T>(pg, sp, r3, r); out_cr = svm_fma<T>(pg, cp, svm_mul<T>(pg, r2, r2), svm_fnma<T>(pg, svm_dup<T>(0.5f), r2, svm_dup<T>(1.0f)));
    }
    else {
        const auto sp = svm_horner<T>(pg, r2, -0x1.5555555555555p-3, 0x1.1111111111111p-7, -0x1.a01a01a01a01ap-13,
            0x1.71de3a556c734p-19, -0x1.ae64567f544e4p-26, 0x1.6124613a86d09p-33,
            -0x1.ae7f3e733b81fp-41, 0x1.952c77030ad4ap-49);
        const auto cp = svm_horner<T>(pg, r2, 0x1.5555555555555p-5, -0x1.6c16c16c16c17p-10, 0x1.a01a01a01a01ap-16,
            -0x1.27e4fb7789f5cp-22, 0x1.1eed8eff8d898p-29, -0x1.93974a8c07c9dp-37,
            0x1.ae7f3e733b81fp-45);
        out_sr = svm_fma<T>(pg, sp, r3, r); out_cr = svm_fma<T>(pg, cp, svm_mul<T>(pg, r2, r2), svm_fnma<T>(pg, svm_dup<T>(0.5), r2, svm_dup<T>(1.0)));
    }
}

template <std::floating_point T>
raze_always_inline void svm_trig_reduce(svbool_t pg, svm_vec_t<T> x, svm_vec_t<T>& r, svm_ivec_t<T>& qi) noexcept {
    constexpr T inv_pio2 = sizeof(T) == 4 ? T(0x1.45f306p-1f) : T(0x1.45f306dc9c883p-1);
    const auto q = svm_rint<T>(pg, svm_mul<T>(pg, x, svm_dup<T>(inv_pio2)));
    qi = svm_cvt_to_i<T>(pg, q);
    if constexpr (sizeof(T) == 4) {
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.92p+0f), x);
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.fb4p-12f), r);
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.4442d2p-24f), r);
    }
    else {
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.921fb54400000p+0), x);
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.0b46118000000p-34), r);
        r = svm_fnma<T>(pg, q, svm_dup<T>(0x1.313198a2e0370p-61), r);
    }
}

template <std::floating_point T> raze_always_inline svbool_t svm_q_odd(svbool_t pg, svm_ivec_t<T> qi) noexcept {
    if constexpr (sizeof(T) == 4) return svcmpne_n_u32(pg, svand_n_u32_x(pg, svreinterpret_u32_s32(qi), 1u), 0u);
    else return svcmpne_n_u64(pg, svand_n_u64_x(pg, svreinterpret_u64_s64(qi), 1ull), 0ull);
}
template <std::floating_point T> raze_always_inline svm_uvec_t<T> svm_q_sign(svbool_t pg, svm_ivec_t<T> qi) noexcept {
    if constexpr (sizeof(T) == 4) return svand_n_u32_x(pg, svlsl_n_u32_x(pg, svreinterpret_u32_s32(qi), 30), 0x80000000u);
    else return svand_n_u64_x(pg, svlsl_n_u64_x(pg, svreinterpret_u64_s64(qi), 62), 0x8000000000000000ull);
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_exp_tail(svbool_t pg, svm_vec_t<T> r) noexcept {
    const auto r2 = svm_mul<T>(pg, r, r);
    if constexpr (sizeof(T) == 4)
        return svm_mul<T>(pg, r2, svm_horner<T>(pg, r, 0x1.000000p-1f, 0x1.555556p-3f, 0x1.5554ecp-5f, 0x1.1112e2p-7f, 0x1.6c16b8p-10f, 0x1.a01a02p-13f));
    else
        return svm_mul<T>(pg, r2, svm_horner<T>(pg, r, 0x1.0000000000000p-1, 0x1.5555555555555p-3, 0x1.5555555555555p-5,
            0x1.1111111111111p-7, 0x1.6c16c16c16c17p-10, 0x1.a01a01a01a01ap-13,
            0x1.a01a01a01a01ap-16, 0x1.71de3a556c734p-19, 0x1.27e4fb7789f5cp-22,
            0x1.ae64567f544e4p-26, 0x1.1eed8eff8d898p-29, 0x1.6124613a86d09p-33,
            0x1.93974a8c07c9dp-37));
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_log_series(svbool_t pg, svm_vec_t<T> u) noexcept {
    const auto u2 = svm_mul<T>(pg, u, u), u3 = svm_mul<T>(pg, u2, u);
    if constexpr (sizeof(T) == 4)
        return svm_fma<T>(pg, u3, svm_horner<T>(pg, u2, 0x1.555556p-1f, 0x1.99999ap-2f, 0x1.249249p-2f, 0x1.c71c72p-3f), svm_add<T>(pg, u, u));
    else
        return svm_fma<T>(pg, u3, svm_horner<T>(pg, u2, 0x1.5555555555555p-1, 0x1.999999999999ap-2, 0x1.2492492492492p-2,
            0x1.c71c71c71c71cp-3, 0x1.745d1745d1746p-3, 0x1.3b13b13b13b14p-3,
            0x1.1111111111111p-3, 0x1.e1e1e1e1e1e1ep-4, 0x1.af286bca1af28p-4,
            0x1.8618618618618p-4, 0x1.642c8590b2164p-4, 0x1.47ae147ae147bp-4), svm_add<T>(pg, u, u));
}
template <std::floating_point T> raze_always_inline void svm_log_core(svbool_t pg, svm_vec_t<T> x, svm_vec_t<T>& ef, svm_vec_t<T>& lm) noexcept {
    constexpr T sqrt2 = sizeof(T) == 4 ? T(0x1.6a09e6p+0f) : T(0x1.6a09e667f3bcdp+0);
    svm_ivec_t<T> ei;
    auto m = svm_norm_pos<T>(pg, x, ei);
    const auto big = svm_cgt<T>(pg, m, svm_dup<T>(sqrt2));
    m = svm_sel<T>(big, svm_mul<T>(pg, m, svm_dup<T>(T(0.5))), m);
    ef = svm_cvt_to_f<T>(pg, ei);
    ef = svm_sel<T>(big, svm_add<T>(pg, ef, svm_dup<T>(T(1))), ef);
    const auto one = svm_dup<T>(T(1));
    lm = svm_log_series<T>(pg, svm_div<T>(pg, svm_sub<T>(pg, m, one), svm_add<T>(pg, m, one)));
}
template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_log_spec(svbool_t pg, svm_vec_t<T> x, svm_vec_t<T> res) noexcept {
    const auto zero = svm_dup<T>(T(0)), inf = svm_dup<T>(std::numeric_limits<T>::infinity()), nan = svm_dup<T>(std::numeric_limits<T>::quiet_NaN());
    res = svm_sel<T>(svm_ceq<T>(pg, x, inf), inf, res);
    res = svm_sel<T>(svm_ceq<T>(pg, x, zero), svm_neg<T>(pg, inf), res);
    res = svm_sel<T>(svm_clt<T>(pg, x, zero), nan, res);
    return svm_sel<T>(svm_is_nan<T>(pg, x), x, res);
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sin_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    svm_vec_t<T> r; svm_ivec_t<T> qi;
    svm_trig_reduce<T>(pg, vx, r, qi);
    svm_vec_t<T> sr, cr; svm_sincos_reduced<T>(pg, r, sr, cr);
    auto res = svm_xor_sign<T>(pg, svm_sel<T>(svm_q_odd<T>(pg, qi), cr, sr), svm_q_sign<T>(pg, qi));
    res = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), vx, res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = svorr_b_z(pg, svm_cgt<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(mf)), svm_is_nan<T>(pg, vx));
    return sve_ret<V>(svm_slow<T>(pg, vx, res, slow, [](T v) raze_always_inline_lambda { return std::sin(v); }));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V cos_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    svm_vec_t<T> r; svm_ivec_t<T> qi;
    svm_trig_reduce<T>(pg, vx, r, qi);
    svm_vec_t<T> sr, cr; svm_sincos_reduced<T>(pg, r, sr, cr);
    svm_ivec_t<T> qi1;
    if constexpr (sizeof(T) == 4) qi1 = svadd_n_s32_x(pg, qi, 1);
    else qi1 = svadd_n_s64_x(pg, qi, 1);
    auto res = svm_xor_sign<T>(pg, svm_sel<T>(svm_q_odd<T>(pg, qi), sr, cr), svm_q_sign<T>(pg, qi1));
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = svorr_b_z(pg, svm_cgt<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(mf)), svm_is_nan<T>(pg, vx));
    return sve_ret<V>(svm_slow<T>(pg, vx, res, slow, [](T v) raze_always_inline_lambda { return std::cos(v); }));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_always_inline void sincos_out_(armsve_tag, V x, V& out_s, V& out_c) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    svm_vec_t<T> r; svm_ivec_t<T> qi;
    svm_trig_reduce<T>(pg, vx, r, qi);
    svm_vec_t<T> sr, cr; svm_sincos_reduced<T>(pg, r, sr, cr);
    const auto sw = svm_q_odd<T>(pg, qi);
    svm_ivec_t<T> qi1;
    if constexpr (sizeof(T) == 4) qi1 = svadd_n_s32_x(pg, qi, 1);
    else qi1 = svadd_n_s64_x(pg, qi, 1);
    auto s = svm_xor_sign<T>(pg, svm_sel<T>(sw, cr, sr), svm_q_sign<T>(pg, qi));
    s = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), vx, s);
    auto c = svm_xor_sign<T>(pg, svm_sel<T>(sw, sr, cr), svm_q_sign<T>(pg, qi1));
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = svorr_b_z(pg, svm_cgt<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(mf)), svm_is_nan<T>(pg, vx));
    if (svptest_any(pg, slow)) [[unlikely]] {
        s = svm_slow<T>(pg, vx, s, slow, [](T v) raze_always_inline_lambda { return std::sin(v); });
        c = svm_slow<T>(pg, vx, c, slow, [](T v) raze_always_inline_lambda { return std::cos(v); });
    }
    out_s = sve_ret<V>(s);
    out_c = sve_ret<V>(c);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armsve_tag, V x) noexcept {
    V s, c;
    sincos_out_<ISA, T>(armsve_tag{}, x, s, c);
    return { s, c };
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_always_inline void sincos_out_(armsve_tag, V x, V& out_s, V& out_c, M mask) noexcept {
    V s, c;
    sincos_out_<ISA, T>(armsve_tag{}, x, s, c);
    out_s = sve_selectz_raw<T>(s, mask);
    out_c = sve_selectz_raw<T>(c, mask);
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_always_inline void sincos_out_(armsve_tag, V x, V& out_s, V& out_c, M mask, V ss, V sc) noexcept {
    V s, c;
    sincos_out_<ISA, T>(armsve_tag{}, x, s, c);
    out_s = sve_select_raw<T>(s, ss, mask);
    out_c = sve_select_raw<T>(c, sc, mask);
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V tan_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    svm_vec_t<T> r; svm_ivec_t<T> qi;
    svm_trig_reduce<T>(pg, vx, r, qi);
    svm_vec_t<T> sr, cr; svm_sincos_reduced<T>(pg, r, sr, cr);
    const auto sw = svm_q_odd<T>(pg, qi);
    auto res = svm_div<T>(pg, svm_sel<T>(sw, svm_neg<T>(pg, cr), sr), svm_sel<T>(sw, sr, cr));
    res = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), vx, res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = svorr_b_z(pg, svm_cgt<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(mf)), svm_is_nan<T>(pg, vx));
    return sve_ret<V>(svm_slow<T>(pg, vx, res, slow, [](T v) raze_always_inline_lambda { return std::tan(v); }));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V cot_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    svm_vec_t<T> r; svm_ivec_t<T> qi;
    svm_trig_reduce<T>(pg, vx, r, qi);
    svm_vec_t<T> sr, cr; svm_sincos_reduced<T>(pg, r, sr, cr);
    const auto sw = svm_q_odd<T>(pg, qi);
    auto res = svm_div<T>(pg, svm_sel<T>(sw, svm_neg<T>(pg, sr), cr), svm_sel<T>(sw, cr, sr));
    res = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), svm_or_sign<T>(pg, svm_dup<T>(std::numeric_limits<T>::infinity()), vx), res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = svorr_b_z(pg, svm_cgt<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(mf)), svm_is_nan<T>(pg, vx));
    return sve_ret<V>(svm_slow<T>(pg, vx, res, slow, [](T v) raze_always_inline_lambda { return cpu_scalar_cot(v); }));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V exp_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    constexpr T ovf = sizeof(T) == 4 ? T(88.722839355f) : T(709.78271289338397);
    constexpr T udf = sizeof(T) == 4 ? T(-103.972076416f) : T(-745.13321910194122);
    const auto xc = svm_min<T>(pg, svm_max<T>(pg, vx, svm_dup<T>(udf - T(1))), svm_dup<T>(ovf + T(1)));
    const auto kf = svm_rint<T>(pg, svm_mul<T>(pg, xc, svm_dup<T>(log2e)));
    auto r = svm_fnma<T>(pg, kf, svm_dup<T>(ln2_hi), xc);
    r = svm_fnma<T>(pg, kf, svm_dup<T>(ln2_lo), r);
    auto res = svm_ldexp<T>(pg, svm_add<T>(pg, svm_dup<T>(T(1)), svm_add<T>(pg, r, svm_exp_tail<T>(pg, r))), svm_cvt_to_i<T>(pg, kf));
    res = svm_sel<T>(svm_cgt<T>(pg, vx, svm_dup<T>(ovf)), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_clt<T>(pg, vx, svm_dup<T>(udf)), svm_dup<T>(T(0)), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V exp2_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T ovf = sizeof(T) == 4 ? T(128.0f) : T(1024.0);
    constexpr T udf = sizeof(T) == 4 ? T(-150.0f) : T(-1075.0);
    const auto xc = svm_min<T>(pg, svm_max<T>(pg, vx, svm_dup<T>(udf)), svm_dup<T>(ovf));
    const auto kf = svm_rint<T>(pg, xc);
    const auto r = svm_mul<T>(pg, svm_sub<T>(pg, xc, kf), svm_dup<T>(ln2));
    auto res = svm_ldexp<T>(pg, svm_add<T>(pg, svm_dup<T>(T(1)), svm_add<T>(pg, r, svm_exp_tail<T>(pg, r))), svm_cvt_to_i<T>(pg, kf));
    res = svm_sel<T>(svm_cge<T>(pg, vx, svm_dup<T>(ovf)), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_cle<T>(pg, vx, svm_dup<T>(udf)), svm_dup<T>(T(0)), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V expm1_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    constexpr T ovf = sizeof(T) == 4 ? T(88.722839355f) : T(709.78271289338397);
    constexpr T udf = sizeof(T) == 4 ? T(-18.0f) : T(-38.0);
    const auto xc = svm_min<T>(pg, svm_max<T>(pg, vx, svm_dup<T>(udf - T(1))), svm_dup<T>(ovf + T(1)));
    const auto kf = svm_rint<T>(pg, svm_mul<T>(pg, xc, svm_dup<T>(log2e)));
    auto r = svm_fnma<T>(pg, kf, svm_dup<T>(ln2_hi), xc);
    r = svm_fnma<T>(pg, kf, svm_dup<T>(ln2_lo), r);
    const auto q = svm_add<T>(pg, r, svm_exp_tail<T>(pg, r));
    const auto s = svm_ldexp<T>(pg, svm_dup<T>(T(1)), svm_cvt_to_i<T>(pg, kf));
    auto res = svm_fma<T>(pg, s, q, svm_sub<T>(pg, s, svm_dup<T>(T(1))));
    res = svm_sel<T>(svm_ceq<T>(pg, kf, svm_dup<T>(T(0))), q, res);
    res = svm_sel<T>(svm_cgt<T>(pg, vx, svm_dup<T>(ovf)), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_clt<T>(pg, vx, svm_dup<T>(udf)), svm_dup<T>(T(-1)), res);
    res = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), vx, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V log_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    svm_vec_t<T> ef, lm; svm_log_core<T>(pg, vx, ef, lm);
    return sve_ret<V>(svm_log_spec<T>(pg, vx, svm_fma<T>(pg, ef, svm_dup<T>(ln2_hi), svm_fma<T>(pg, ef, svm_dup<T>(ln2_lo), lm))));
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V log2_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    svm_vec_t<T> ef, lm; svm_log_core<T>(pg, vx, ef, lm);
    return sve_ret<V>(svm_log_spec<T>(pg, vx, svm_fma<T>(pg, lm, svm_dup<T>(log2e), ef)));
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V log10_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T l10_hi = sizeof(T) == 4 ? T(0x1.344000p-2f) : T(0x1.34413509f0000p-2);
    constexpr T l10_lo = sizeof(T) == 4 ? T(0x1.3509f8p-18f) : T(0x1.e7fbcc47c4acdp-40);
    constexpr T log10e = sizeof(T) == 4 ? T(0x1.bcb7b2p-2f) : T(0x1.bcb7b1526e50ep-2);
    svm_vec_t<T> ef, lm; svm_log_core<T>(pg, vx, ef, lm);
    return sve_ret<V>(svm_log_spec<T>(pg, vx, svm_fma<T>(pg, ef, svm_dup<T>(l10_hi), svm_fma<T>(pg, ef, svm_dup<T>(l10_lo), svm_mul<T>(pg, lm, svm_dup<T>(log10e))))));
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V log1p_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    const auto one = svm_dup<T>(T(1));
    const auto sm = svm_log_series<T>(pg, svm_div<T>(pg, vx, svm_add<T>(pg, svm_dup<T>(T(2)), vx)));
    const auto u = svm_add<T>(pg, one, vx);
    const auto c = svm_sel<T>(svm_clt<T>(pg, vx, svm_dup<T>(T(1.0e8))), svm_sub<T>(pg, svm_sub<T>(pg, u, one), vx), svm_dup<T>(T(0)));
    const auto corr = svm_sel<T>(svm_cgt<T>(pg, u, svm_dup<T>(T(0))), svm_div<T>(pg, c, u), svm_dup<T>(T(0)));
    const auto lg = svm_sub<T>(pg, svm_from<T>(log_<ISA, T>(armsve_tag{}, sve_ret<V>(u))), corr);
    auto res = svm_sel<T>(svm_cle<T>(pg, svm_abs<T>(pg, vx), svm_dup<T>(T(0.35))), sm, lg);
    res = svm_sel<T>(svm_ceq<T>(pg, vx, svm_dup<T>(T(0))), vx, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V atan_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T tan_pi8 = sizeof(T) == 4 ? T(0.41421356f) : T(0.4142135623730950488);
    constexpr T tan_3pi8 = sizeof(T) == 4 ? T(2.41421356f) : T(2.4142135623730950488);
    constexpr T pio4 = sizeof(T) == 4 ? T(0x1.921fb6p-1f) : T(0x1.921fb54442d18p-1);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    const auto one = svm_dup<T>(T(1)), a = svm_abs<T>(pg, vx);
    const auto m_mid = svm_cgt<T>(pg, a, svm_dup<T>(tan_pi8));
    const auto m_big = svm_cgt<T>(pg, a, svm_dup<T>(tan_3pi8));
    auto z = svm_sel<T>(m_mid, svm_div<T>(pg, svm_sub<T>(pg, a, one), svm_add<T>(pg, a, one)), a);
    auto off = svm_sel<T>(m_mid, svm_dup<T>(pio4), svm_dup<T>(T(0)));
    z = svm_sel<T>(m_big, svm_neg<T>(pg, svm_div<T>(pg, one, a)), z);
    off = svm_sel<T>(m_big, svm_dup<T>(pio2), off);
    const auto z2 = svm_mul<T>(pg, z, z), z3 = svm_mul<T>(pg, z2, z);
    svm_vec_t<T> poly;
    if constexpr (sizeof(T) == 4)
        poly = svm_fma<T>(pg, svm_horner<T>(pg, z2, -0x1.555556p-2f, 0x1.99999ap-3f, -0x1.24924ap-3f, 0x1.c71c72p-4f,
            -0x1.745d18p-4f, 0x1.3b13b2p-4f, -0x1.111112p-4f, 0x1.e1e1e2p-5f), z3, z);
    else
        poly = svm_fma<T>(pg, svm_horner<T>(pg, z2, -0x1.5555555555555p-2, 0x1.999999999999ap-3, -0x1.2492492492492p-3,
            0x1.c71c71c71c71cp-4, -0x1.745d1745d1746p-4, 0x1.3b13b13b13b14p-4,
            -0x1.1111111111111p-4, 0x1.e1e1e1e1e1e1ep-5, -0x1.af286bca1af28p-5,
            0x1.8618618618618p-5, -0x1.642c8590b2164p-5, 0x1.47ae147ae147bp-5,
            -0x1.2f684bda12f68p-5, 0x1.1a7b9611a7b96p-5, -0x1.0842108421084p-5,
            0x1.f07c1f07c1f08p-6, -0x1.d41d41d41d41dp-6, 0x1.bacf914c1bad0p-6,
            -0x1.a41a41a41a41ap-6, 0x1.8f9c18f9c18fap-6), z3, z);
    auto res = svm_add<T>(pg, off, poly);
    res = svm_sel<T>(svm_is_inf<T>(pg, a), svm_dup<T>(pio2), res);
    res = svm_sel<T>(svm_ceq<T>(pg, a, svm_dup<T>(T(0))), a, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_or_sign<T>(pg, res, vx)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V atan2_(armsve_tag, V y, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vy = svm_from<T>(y);
    const auto vx = svm_from<T>(x);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    constexpr T pi = sizeof(T) == 4 ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
    const auto zero = svm_dup<T>(T(0)), ay = svm_abs<T>(pg, vy), ax = svm_abs<T>(pg, vx);
    const auto sw = svm_cgt<T>(pg, ay, ax);
    const auto q = sve_ret<V>(svm_div<T>(pg, svm_sel<T>(sw, ax, ay), svm_sel<T>(sw, ay, ax)));
    auto r = svm_from<T>(atan_<ISA, T>(armsve_tag{}, q));
    r = svm_sel<T>(sw, svm_sub<T>(pg, svm_dup<T>(pio2), r), r);
    r = svm_sel<T>(svm_clt<T>(pg, vx, zero), svm_sub<T>(pg, svm_dup<T>(pi), r), r);
    r = svm_or_sign<T>(pg, r, vy);
    const auto slow = svorr_b_z(pg, svorr_b_z(pg, svm_ceq<T>(pg, vx, zero), svm_ceq<T>(pg, vy, zero)),
        svorr_b_z(pg, svm_is_nf<T>(pg, vx), svm_is_nf<T>(pg, vy)));
    return sve_ret<V>(svm_slow_bin<T>(pg, vy, vx, r, slow, [](T a, T b) raze_always_inline_lambda { return std::atan2(a, b); }));
}

template <std::floating_point T> raze_always_inline svm_vec_t<T> svm_asin_poly(svbool_t pg, svm_vec_t<T> s, svm_vec_t<T> z) noexcept {
    const auto sz = svm_mul<T>(pg, s, z);
    if constexpr (sizeof(T) == 4)
        return svm_fma<T>(pg, svm_horner<T>(pg, z, 0x1.555556p-3f, 0x1.333334p-4f, 0x1.6db6dcp-5f,
            0x1.f1c71cp-6f, 0x1.6e8ba2p-6f, 0x1.1c4ec4p-6f, 0x1.c9999ap-7f,
            0x1.7a8788p-7f, 0x1.3fde50p-7f, 0x1.12ef3cp-7f, 0x1.df3bd4p-8f), sz, s);
    else {
        const auto z2 = svm_mul<T>(pg, z, z);
        const auto pe = svm_horner<T>(pg, z2, 0x1.5555555555555p-3, 0x1.6db6db6db6db7p-5, 0x1.6e8ba2e8ba2e9p-6,
            0x1.c99999999999ap-7, 0x1.3fde50d79435ep-7, 0x1.df3bd37a6f4dfp-8,
            0x1.782dda12f684cp-8, 0x1.31683bdef7bdfp-8, 0x1.fcaf8fb6db6dbp-9,
            0x1.b026f57b13b14p-9, 0x1.750de64d7d05fp-9, 0x1.464c0950f7d47p-9);
        const auto po = svm_horner<T>(pg, z2, 0x1.3333333333333p-4, 0x1.f1c71c71c71c7p-6, 0x1.1c4ec4ec4ec4fp-6,
            0x1.7a87878787878p-7, 0x1.12ef3cf3cf3cfp-7, 0x1.a6863d70a3d71p-8,
            0x1.51ba308d3dcb1p-8, 0x1.15ee9d45d1746p-8, 0x1.d3d2a8e0dd67dp-9,
            0x1.90cb77f60c7cep-9, 0x1.5c5f56efaaaabp-9, 0x1.3275586c5f2f0p-9);
        return svm_fma<T>(pg, svm_fma<T>(pg, po, z, pe), sz, s);
    }
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V asin_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    const auto one = svm_dup<T>(T(1)), a = svm_abs<T>(pg, vx);
    const auto big = svm_cgt<T>(pg, a, svm_dup<T>(T(0.5)));
    const auto z = svm_sel<T>(big, svm_mul<T>(pg, svm_dup<T>(T(0.5)), svm_sub<T>(pg, one, a)), svm_mul<T>(pg, a, a));
    const auto p = svm_asin_poly<T>(pg, svm_sel<T>(big, svm_sqrt<T>(pg, z), a), z);
    auto res = svm_or_sign<T>(pg, svm_sel<T>(big, svm_fnma<T>(pg, svm_dup<T>(T(2)), p, svm_dup<T>(pio2)), p), vx);
    res = svm_sel<T>(svm_cgt<T>(pg, a, one), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V acos_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    constexpr T pi = sizeof(T) == 4 ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
    const auto one = svm_dup<T>(T(1)), a = svm_abs<T>(pg, vx);
    const auto big = svm_cgt<T>(pg, a, svm_dup<T>(T(0.5)));
    const auto z = svm_sel<T>(big, svm_mul<T>(pg, svm_dup<T>(T(0.5)), svm_sub<T>(pg, one, a)), svm_mul<T>(pg, a, a));
    const auto p = svm_asin_poly<T>(pg, svm_sel<T>(big, svm_sqrt<T>(pg, z), a), z);
    const auto r_sm = svm_sub<T>(pg, svm_dup<T>(pio2), svm_or_sign<T>(pg, p, vx));
    const auto two_p = svm_add<T>(pg, p, p);
    const auto r_bg = svm_sel<T>(svm_clt<T>(pg, vx, svm_dup<T>(T(0))), svm_sub<T>(pg, svm_dup<T>(pi), two_p), two_p);
    auto res = svm_sel<T>(big, r_bg, r_sm);
    res = svm_sel<T>(svm_cgt<T>(pg, a, one), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sinh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T half_ovf = sizeof(T) == 4 ? T(88.0f) : T(709.0);
    const auto half = svm_dup<T>(T(0.5)), a = svm_abs<T>(pg, vx);
    const auto a2 = svm_mul<T>(pg, a, a), a3 = svm_mul<T>(pg, a2, a);
    svm_vec_t<T> sm;
    if constexpr (sizeof(T) == 4) sm = svm_fma<T>(pg, svm_horner<T>(pg, a2, 0x1.555556p-3f, 0x1.111112p-7f, 0x1.a01a02p-13f, 0x1.71de3ap-19f, 0x1.ae6456p-26f), a3, a);
    else sm = svm_fma<T>(pg, svm_horner<T>(pg, a2, 0x1.5555555555555p-3, 0x1.1111111111111p-7, 0x1.a01a01a01a01ap-13,
        0x1.71de3a556c734p-19, 0x1.ae64567f544e4p-26, 0x1.6124613a86d09p-33,
        0x1.ae7f3e733b81fp-41, 0x1.952c77030ad4ap-49, 0x1.2f49b46814157p-57, 0x1.71b8ef6dcf572p-66), a3, a);
    const auto e = svm_from<T>(exp_<ISA, T>(armsve_tag{}, sve_ret<V>(a)));
    const auto med = svm_mul<T>(pg, half, svm_sub<T>(pg, e, svm_div<T>(pg, svm_dup<T>(T(1)), e)));
    const auto ah = sve_ret<V>(svm_mul<T>(pg, a, half));
    const auto h = svm_from<T>(exp_<ISA, T>(armsve_tag{}, ah));
    const auto big = svm_mul<T>(pg, svm_mul<T>(pg, half, h), h);
    auto res = svm_sel<T>(svm_cle<T>(pg, a, svm_dup<T>(T(1))), sm, med);
    res = svm_or_sign<T>(pg, svm_sel<T>(svm_cgt<T>(pg, a, svm_dup<T>(half_ovf)), big, res), vx);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V cosh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T half_ovf = sizeof(T) == 4 ? T(88.0f) : T(709.0);
    const auto half = svm_dup<T>(T(0.5)), a = svm_abs<T>(pg, vx);
    const auto e = svm_from<T>(exp_<ISA, T>(armsve_tag{}, sve_ret<V>(a)));
    const auto med = svm_mul<T>(pg, half, svm_add<T>(pg, e, svm_div<T>(pg, svm_dup<T>(T(1)), e)));
    const auto ah = sve_ret<V>(svm_mul<T>(pg, a, half));
    const auto h = svm_from<T>(exp_<ISA, T>(armsve_tag{}, ah));
    const auto big = svm_mul<T>(pg, svm_mul<T>(pg, half, h), h);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_sel<T>(svm_cgt<T>(pg, a, svm_dup<T>(half_ovf)), big, med)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V tanh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T sat_lim = sizeof(T) == 4 ? T(9.1f) : T(19.1);
    const auto two = svm_dup<T>(T(2)), a = svm_abs<T>(pg, vx);
    const auto a2 = sve_ret<V>(svm_mul<T>(pg, two, a));
    const auto t = svm_from<T>(expm1_<ISA, T>(armsve_tag{}, a2));
    auto res = svm_div<T>(pg, t, svm_add<T>(pg, t, two));
    res = svm_sel<T>(svm_cgt<T>(pg, a, svm_dup<T>(sat_lim)), svm_dup<T>(T(1)), res);
    res = svm_sel<T>(svm_ceq<T>(pg, a, svm_dup<T>(T(0))), a, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_or_sign<T>(pg, res, vx)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V cbrt_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T sub_scale = sizeof(T) == 4 ? T(16777216.0f) : T(18014398509481984.0);
    constexpr T sub_inv = sizeof(T) == 4 ? T(0.00390625f) : T(0.000003814697265625);
    constexpr T min_norm = sizeof(T) == 4 ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1p120f) : T(0x1p1016);
    constexpr T big_scale = sizeof(T) == 4 ? T(0x1p-24f) : T(0x1p-54);
    constexpr T big_inv = sizeof(T) == 4 ? T(256.0f) : T(262144.0);
    const auto a0 = svm_abs<T>(pg, vx);
    const auto is_sub = svm_clt<T>(pg, a0, svm_dup<T>(min_norm));
    const auto is_big = svm_cgt<T>(pg, a0, svm_dup<T>(big_lim));
    auto a = svm_sel<T>(is_sub, svm_mul<T>(pg, a0, svm_dup<T>(sub_scale)), a0);
    a = svm_sel<T>(is_big, svm_mul<T>(pg, a0, svm_dup<T>(big_scale)), a);
    svm_vec_t<T> y;
    if constexpr (sizeof(T) == 4) {
        const auto ai = svreinterpret_s32_f32(a);
        y = svreinterpret_f32_s32(svadd_n_s32_x(pg, svcvt_s32_f32_x(pg, svmul_n_f32_x(pg, svcvt_f32_s32_x(pg, ai), 1.0f / 3.0f)), 0x2a517d47));
    }
    else {
        const auto ai = svreinterpret_u64_f64(a);
        y = svreinterpret_f64_u64(svadd_n_u64_x(pg, svdiv_n_u64_x(pg, ai, 3ull), 0x2a9f7893e6b00000ull));
    }
    const auto two = svm_dup<T>(T(2));
    auto halley = [&](svm_vec_t<T> yn) raze_always_inline_lambda {
        const auto y3 = svm_mul<T>(pg, svm_mul<T>(pg, yn, yn), yn);
        return svm_mul<T>(pg, yn, svm_div<T>(pg, svm_fma<T>(pg, two, a, y3), svm_fma<T>(pg, two, y3, a)));
    };
    y = halley(y); y = halley(y);
    if constexpr (sizeof(T) == 8) y = halley(y);
    auto res = svm_sel<T>(is_sub, svm_mul<T>(pg, y, svm_dup<T>(sub_inv)), y);
    res = svm_sel<T>(is_big, svm_mul<T>(pg, y, svm_dup<T>(big_inv)), res);
    res = svm_sel<T>(svorr_b_z(pg, svm_ceq<T>(pg, a0, svm_dup<T>(T(0))), svm_is_nf<T>(pg, a0)), a0, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_or_sign<T>(pg, res, vx)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V hypot_(armsve_tag, V x, V y) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    const auto vy = svm_from<T>(y);
    const auto zero = svm_dup<T>(T(0)), inf = svm_dup<T>(std::numeric_limits<T>::infinity());
    const auto a = svm_abs<T>(pg, vx), b = svm_abs<T>(pg, vy);
    const auto m = svm_max<T>(pg, a, b), n = svm_min<T>(pg, a, b);
    const auto m_safe = svm_sel<T>(svorr_b_z(pg, svm_ceq<T>(pg, m, zero), svm_is_nf<T>(pg, m)), svm_dup<T>(T(1)), m);
    svm_ivec_t<T> e;
    (void)svm_norm_pos<T>(pg, m_safe, e);
    svm_ivec_t<T> neg_e;
    if constexpr (sizeof(T) == 4) neg_e = svneg_s32_x(pg, e);
    else neg_e = svneg_s64_x(pg, e);
    const auto ms = svm_ldexp<T>(pg, m_safe, neg_e), ns = svm_ldexp<T>(pg, n, neg_e);
    auto res = svm_ldexp<T>(pg, svm_sqrt<T>(pg, svm_fma<T>(pg, ms, ms, svm_mul<T>(pg, ns, ns))), e);
    res = svm_sel<T>(svm_ceq<T>(pg, m, zero), zero, res);
    res = svm_sel<T>(svorr_b_z(pg, svm_is_nan<T>(pg, a), svm_is_nan<T>(pg, b)), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return sve_ret<V>(svm_sel<T>(svorr_b_z(pg, svm_is_inf<T>(pg, a), svm_is_inf<T>(pg, b)), inf, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V pow_(armsve_tag, V x, V y) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    const auto vy = svm_from<T>(y);
    const auto zero = svm_dup<T>(T(0));
    const auto bad_x = svorr_b_z(pg, svorr_b_z(pg, svm_cle<T>(pg, vx, zero), svm_ceq<T>(pg, vx, svm_dup<T>(T(1)))), svm_is_nf<T>(pg, vx));
    const auto bad_y = svorr_b_z(pg, svm_ceq<T>(pg, vy, zero), svm_is_nf<T>(pg, vy));
    const auto xs = svm_sel<T>(bad_x, svm_dup<T>(T(1)), vx);
    const auto ys = svm_sel<T>(bad_y, svm_dup<T>(T(1)), vy);
    svm_vec_t<T> ef, lm; svm_log_core<T>(pg, xs, ef, lm);
    constexpr T l2e_hi = sizeof(T) == 4 ? T(0x1.714000p+0f) : T(0x1.71547652b8000p+0);
    constexpr T l2e_lo = sizeof(T) == 4 ? T(0x1.47652cp-12f) : T(0x1.7f0bbbe87fed0p-43);
    const auto lm_hi = svm_mul<T>(pg, lm, svm_dup<T>(l2e_hi)), lm_lo = svm_mul<T>(pg, lm, svm_dup<T>(l2e_lo));
    const auto l_hi = svm_add<T>(pg, ef, lm_hi);
    const auto l_lo = svm_add<T>(pg, svm_sub<T>(pg, lm_hi, svm_sub<T>(pg, l_hi, ef)), lm_lo);
    const auto p_hi = svm_mul<T>(pg, ys, l_hi);
    const auto p_lo = svm_fma<T>(pg, ys, l_lo, svm_fms<T>(pg, ys, l_hi, p_hi));
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T ovf = sizeof(T) == 4 ? T(128.0f) : T(1024.0);
    constexpr T udf = sizeof(T) == 4 ? T(-150.0f) : T(-1075.0);
    const auto pc = svm_min<T>(pg, svm_max<T>(pg, p_hi, svm_dup<T>(udf)), svm_dup<T>(ovf));
    const auto kf = svm_rint<T>(pg, pc);
    const auto r = svm_mul<T>(pg, svm_add<T>(pg, svm_sub<T>(pg, pc, kf), p_lo), svm_dup<T>(ln2));
    auto res = svm_ldexp<T>(pg, svm_add<T>(pg, svm_dup<T>(T(1)), svm_add<T>(pg, r, svm_exp_tail<T>(pg, r))), svm_cvt_to_i<T>(pg, kf));
    res = svm_sel<T>(svm_cge<T>(pg, p_hi, svm_dup<T>(ovf)), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_cle<T>(pg, p_hi, svm_dup<T>(udf)), zero, res);
    return sve_ret<V>(svm_slow_bin<T>(pg, vx, vy, res, svorr_b_z(pg, bad_x, bad_y), [](T a, T b) raze_always_inline_lambda { return std::pow(a, b); }));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V exp10_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T log2_10 = sizeof(T) == 4 ? T(0x1.a934f0p+1f) : T(0x1.a934f0979a371p+1);
    constexpr T l10_2_hi = sizeof(T) == 4 ? T(0x1.344000p-2f) : T(0x1.3441350000000p-2);
    constexpr T l10_2_lo = sizeof(T) == 4 ? T(0x1.3509f8p-18f) : T(0x1.3ef3fde623e25p-31);
    constexpr T ln10_hi = sizeof(T) == 4 ? T(0x1.268000p+1f) : T(0x1.26bb1b8000000p+1);
    constexpr T ln10_lo = sizeof(T) == 4 ? T(0x1.d8dddap-10f) : T(0x1.daaa8ac16ea57p-26);
    constexpr T ovf = sizeof(T) == 4 ? T(38.531841f) : T(308.2547155599167);
    constexpr T udf = sizeof(T) == 4 ? T(-45.154499f) : T(-323.6072453387798);
    const auto xc = svm_min<T>(pg, svm_max<T>(pg, vx, svm_dup<T>(udf - T(1))), svm_dup<T>(ovf + T(1)));
    const auto kf = svm_rint<T>(pg, svm_mul<T>(pg, xc, svm_dup<T>(log2_10)));
    auto f = svm_fnma<T>(pg, kf, svm_dup<T>(l10_2_hi), xc);
    f = svm_fnma<T>(pg, kf, svm_dup<T>(l10_2_lo), f);
    const auto r = svm_fma<T>(pg, f, svm_dup<T>(ln10_lo), svm_mul<T>(pg, f, svm_dup<T>(ln10_hi)));
    auto res = svm_ldexp<T>(pg, svm_add<T>(pg, svm_dup<T>(T(1)), svm_add<T>(pg, r, svm_exp_tail<T>(pg, r))), svm_cvt_to_i<T>(pg, kf));
    res = svm_sel<T>(svm_cgt<T>(pg, vx, svm_dup<T>(ovf)), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_clt<T>(pg, vx, svm_dup<T>(udf)), svm_dup<T>(T(0)), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V asinh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1.0p12f) : T(0x1.0p27);
    constexpr T small_lim = sizeof(T) == 4 ? T(0x1.0p-12f) : T(0x1.0p-27);
    const auto one = svm_dup<T>(T(1)), a = svm_abs<T>(pg, vx), a2 = svm_mul<T>(pg, a, a);
    const auto t = svm_add<T>(pg, a, svm_div<T>(pg, a2, svm_add<T>(pg, one, svm_sqrt<T>(pg, svm_add<T>(pg, one, a2)))));
    auto res = svm_from<T>(log1p_<ISA, T>(armsve_tag{}, sve_ret<V>(t)));
    const auto lg = svm_from<T>(log_<ISA, T>(armsve_tag{}, sve_ret<V>(a)));
    res = svm_sel<T>(svm_cge<T>(pg, a, svm_dup<T>(big_lim)), svm_add<T>(pg, lg, svm_dup<T>(ln2)), res);
    res = svm_sel<T>(svm_clt<T>(pg, a, svm_dup<T>(small_lim)), a, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_or_sign<T>(pg, res, vx)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V acosh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1.0p12f) : T(0x1.0p27);
    const auto one = svm_dup<T>(T(1)), two = svm_dup<T>(T(2));
    const auto xs = svm_max<T>(pg, vx, one), ts = svm_max<T>(pg, svm_sub<T>(pg, vx, one), svm_dup<T>(T(0)));
    const auto arg = svm_add<T>(pg, ts, svm_sqrt<T>(pg, svm_fma<T>(pg, ts, ts, svm_mul<T>(pg, two, ts))));
    auto res = svm_from<T>(log1p_<ISA, T>(armsve_tag{}, sve_ret<V>(arg)));
    const auto lg = svm_from<T>(log_<ISA, T>(armsve_tag{}, sve_ret<V>(xs)));
    res = svm_sel<T>(svm_cge<T>(pg, xs, svm_dup<T>(big_lim)), svm_add<T>(pg, lg, svm_dup<T>(ln2)), res);
    res = svm_sel<T>(svm_clt<T>(pg, vx, one), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V atanh_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    const auto one = svm_dup<T>(T(1)), half = svm_dup<T>(T(0.5)), two = svm_dup<T>(T(2));
    const auto a = svm_abs<T>(pg, vx);
    const auto u = svm_sel<T>(svm_clt<T>(pg, a, one), svm_div<T>(pg, svm_mul<T>(pg, two, a), svm_sub<T>(pg, one, a)), svm_dup<T>(T(0)));
    auto res = svm_mul<T>(pg, half, svm_from<T>(log1p_<ISA, T>(armsve_tag{}, sve_ret<V>(u))));
    res = svm_sel<T>(svm_ceq<T>(pg, a, one), svm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = svm_sel<T>(svm_cgt<T>(pg, a, one), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    res = svm_sel<T>(svm_ceq<T>(pg, a, svm_dup<T>(T(0))), a, res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, svm_or_sign<T>(pg, res, vx)));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sinc_pi_(armsve_tag, V x) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    const auto one = svm_dup<T>(T(1)), a = svm_abs<T>(pg, vx), x2 = svm_mul<T>(pg, vx, vx);
    const auto sm = svm_fnma<T>(pg, x2, svm_fnma<T>(pg, x2, svm_dup<T>(T(1.0 / 120.0)), svm_dup<T>(T(1.0 / 6.0))), one);
    const auto xs = svm_sel<T>(svm_ceq<T>(pg, a, svm_dup<T>(T(0))), one, vx);
    auto res = svm_div<T>(pg, svm_from<T>(sin_<ISA, T>(armsve_tag{}, sve_ret<V>(xs))), xs);
    res = svm_sel<T>(svm_clt<T>(pg, a, svm_dup<T>(sizeof(T) == 4 ? T(1e-3f) : T(1e-4))), sm, res);
    res = svm_sel<T>(svm_is_inf<T>(pg, a), svm_dup<T>(T(0)), res);
    return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V fdim_(armsve_tag, V x, V y) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x), vy = svm_from<T>(y);
    const auto r = svm_max<T>(pg, svm_sub<T>(pg, vx, vy), svm_dup<T>(T(0)));
    return sve_ret<V>(svm_sel<T>(svorr_b_z(pg, svm_is_nan<T>(pg, vx), svm_is_nan<T>(pg, vy)), svm_add<T>(pg, vx, vy), r));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V hypot_(armsve_tag, V x, V y, V z) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x), vy = svm_from<T>(y), vz = svm_from<T>(z);
    const auto zero = svm_dup<T>(T(0)), inf = svm_dup<T>(std::numeric_limits<T>::infinity());
    const auto a = svm_abs<T>(pg, vx), b = svm_abs<T>(pg, vy), c = svm_abs<T>(pg, vz);
    const auto m = svm_max<T>(pg, svm_max<T>(pg, a, b), c);
    const auto m_safe = svm_sel<T>(svorr_b_z(pg, svm_ceq<T>(pg, m, zero), svm_is_nf<T>(pg, m)), svm_dup<T>(T(1)), m);
    svm_ivec_t<T> e; (void)svm_norm_pos<T>(pg, m_safe, e);
    svm_ivec_t<T> neg_e;
    if constexpr (sizeof(T) == 4) neg_e = svneg_s32_x(pg, e);
    else neg_e = svneg_s64_x(pg, e);
    const auto as_ = svm_ldexp<T>(pg, a, neg_e), bs_ = svm_ldexp<T>(pg, b, neg_e), cs_ = svm_ldexp<T>(pg, c, neg_e);
    auto res = svm_ldexp<T>(pg, svm_sqrt<T>(pg, svm_fma<T>(pg, as_, as_, svm_fma<T>(pg, bs_, bs_, svm_mul<T>(pg, cs_, cs_)))), e);
    res = svm_sel<T>(svm_ceq<T>(pg, m, zero), zero, res);
    res = svm_sel<T>(svorr_b_z(pg, svorr_b_z(pg, svm_is_nan<T>(pg, a), svm_is_nan<T>(pg, b)), svm_is_nan<T>(pg, c)), svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return sve_ret<V>(svm_sel<T>(svorr_b_z(pg, svorr_b_z(pg, svm_is_inf<T>(pg, a), svm_is_inf<T>(pg, b)), svm_is_inf<T>(pg, c)), inf, res));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, class Fn>
raze_nodiscard raze_always_inline V svm_map_u(V x, Fn fn) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x);
    return sve_ret<V>(svm_slow<T>(pg, vx, vx, pg, fn));
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, class Fn>
raze_nodiscard raze_always_inline V svm_map_b(V x, V y, Fn fn) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto vx = svm_from<T>(x), vy = svm_from<T>(y);
    return sve_ret<V>(svm_slow_bin<T>(pg, vx, vy, vx, pg, fn));
}

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V erf_(armsve_tag, V x) noexcept { return svm_map_u<ISA, T>(x, [](T v){ return std::erf(v); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V erfc_(armsve_tag, V x) noexcept { return svm_map_u<ISA, T>(x, [](T v){ return std::erfc(v); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V lgamma_(armsve_tag, V x) noexcept { return svm_map_u<ISA, T>(x, [](T v){ return std::lgamma(v); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V tgamma_(armsve_tag, V x) noexcept { return svm_map_u<ISA, T>(x, [](T v){ return std::tgamma(v); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V fmod_(armsve_tag, V x, V y) noexcept { return svm_map_b<ISA, T>(x, y, [](T a, T b){ return std::fmod(a, b); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V remainder_(armsve_tag, V x, V y) noexcept { return svm_map_b<ISA, T>(x, y, [](T a, T b){ return std::remainder(a, b); }); }
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V lerp_(armsve_tag, V a, V b, V t) noexcept {
    const auto pg = sve_ptrue_for<V, T>();
    const auto va = svm_from<T>(a), vb = svm_from<T>(b), vt = svm_from<T>(t);
    const auto zero = svm_dup<T>(T(0)), one = svm_dup<T>(T(1));
    const auto exact = svorr_b_z(pg, svand_b_z(pg, svm_cle<T>(pg, va, zero), svm_cge<T>(pg, vb, zero)),
        svand_b_z(pg, svm_cge<T>(pg, va, zero), svm_cle<T>(pg, vb, zero)));
    const auto xl = svm_fma<T>(pg, vt, vb, svm_fnma<T>(pg, vt, va, va));
    const auto xe = svm_fma<T>(pg, vt, svm_sub<T>(pg, vb, va), va);
    auto r = svm_sel<T>(svorr_b_z(pg, exact, svm_ceq<T>(pg, vt, one)), xl, xe);
    r = svm_sel<T>(svm_ceq<T>(pg, vt, one), vb, r);
    r = svm_sel<T>(svm_ceq<T>(pg, va, vb), va, r);
    const auto nan = svorr_b_z(pg, svorr_b_z(pg, svm_is_nan<T>(pg, va), svm_is_nan<T>(pg, vb)), svm_is_nan<T>(pg, vt));
    return sve_ret<V>(svm_sel<T>(nan, svm_dup<T>(std::numeric_limits<T>::quiet_NaN()), r));
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V midpoint_(armsve_tag, V a, V b) noexcept {
    if constexpr (std::floating_point<T>) {
        const auto pg = sve_ptrue_for<V, T>();
        const auto va = svm_from<T>(a), vb = svm_from<T>(b), half = svm_dup<T>(T(0.5));
        constexpr T hi = std::numeric_limits<T>::max() / T(2);
        const auto safe = svand_b_z(pg, svm_cle<T>(pg, svm_abs<T>(pg, va), svm_dup<T>(hi)), svm_cle<T>(pg, svm_abs<T>(pg, vb), svm_dup<T>(hi)));
        const auto rs = svm_mul<T>(pg, svm_add<T>(pg, va, vb), half);
        const auto rh = svm_fma<T>(pg, half, vb, svm_mul<T>(pg, half, va));
        return sve_ret<V>(svm_sel<T>(svm_ceq<T>(pg, va, vb), va, svm_sel<T>(safe, rs, rh)));
    }
    else {
        const sizetype vl = static_cast<sizetype>(sve_vl_for<V, T>());
        constexpr sizetype max_stack = 256u / sizeof(T);
        auto run = [&](T* ba, T* bb) {
            if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) { svst1_s8(svptrue_b8(), ba, sve_s8(a)); svst1_s8(svptrue_b8(), bb, sve_s8(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_s8(svptrue_b8(), ba)); }
            else if constexpr (sizeof(T) == 1) { svst1_u8(svptrue_b8(), ba, sve_u8(a)); svst1_u8(svptrue_b8(), bb, sve_u8(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_u8(svptrue_b8(), ba)); }
            else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) { svst1_s16(svptrue_b16(), ba, sve_s16(a)); svst1_s16(svptrue_b16(), bb, sve_s16(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_s16(svptrue_b16(), ba)); }
            else if constexpr (sizeof(T) == 2) { svst1_u16(svptrue_b16(), ba, sve_u16(a)); svst1_u16(svptrue_b16(), bb, sve_u16(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_u16(svptrue_b16(), ba)); }
            else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) { svst1_s32(svptrue_b32(), ba, sve_s32(a)); svst1_s32(svptrue_b32(), bb, sve_s32(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_s32(svptrue_b32(), ba)); }
            else if constexpr (sizeof(T) == 4) { svst1_u32(svptrue_b32(), ba, sve_u32(a)); svst1_u32(svptrue_b32(), bb, sve_u32(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_u32(svptrue_b32(), ba)); }
            else if constexpr (std::is_signed_v<T>) { svst1_s64(svptrue_b64(), ba, sve_s64(a)); svst1_s64(svptrue_b64(), bb, sve_s64(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_s64(svptrue_b64(), ba)); }
            else { svst1_u64(svptrue_b64(), ba, sve_u64(a)); svst1_u64(svptrue_b64(), bb, sve_u64(b)); for (sizetype i = 0; i < vl; ++i) ba[i] = std::midpoint(ba[i], bb[i]); return sve_ret<V>(svld1_u64(svptrue_b64(), ba)); }
        };
        if (vl <= max_stack) { alignas(64) T ba[max_stack]{}, bb[max_stack]{}; return run(ba, bb); }
        T* ba = static_cast<T*>(std::calloc(vl, sizeof(T))); T* bb = static_cast<T*>(std::calloc(vl, sizeof(T)));
        V out = a; if (ba && bb) out = run(ba, bb); std::free(ba); std::free(bb); return out;
    }
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V>
raze_nodiscard raze_always_inline V sign_(armsve_tag, V x) noexcept {
    if constexpr (std::floating_point<T>) {
        const auto pg = sve_ptrue_for<V, T>();
        const auto vx = svm_from<T>(x), zero = svm_dup<T>(T(0)), one = svm_dup<T>(T(1));
        auto r = svm_sel<T>(svm_cgt<T>(pg, vx, zero), one, svm_neg<T>(pg, one));
        r = svm_sel<T>(svm_ceq<T>(pg, vx, zero), vx, r);
        return sve_ret<V>(svm_sel<T>(svm_is_nan<T>(pg, vx), vx, r));
    }
    else {
        const sizetype vl = static_cast<sizetype>(sve_vl_for<V, T>());
        constexpr sizetype max_stack = 256u / sizeof(T);
        auto run = [&](T* bx) {
            if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) { svst1_s8(svptrue_b8(), bx, sve_s8(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_s8(svptrue_b8(), bx)); }
            else if constexpr (sizeof(T) == 1) { svst1_u8(svptrue_b8(), bx, sve_u8(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_u8(svptrue_b8(), bx)); }
            else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) { svst1_s16(svptrue_b16(), bx, sve_s16(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_s16(svptrue_b16(), bx)); }
            else if constexpr (sizeof(T) == 2) { svst1_u16(svptrue_b16(), bx, sve_u16(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_u16(svptrue_b16(), bx)); }
            else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) { svst1_s32(svptrue_b32(), bx, sve_s32(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_s32(svptrue_b32(), bx)); }
            else if constexpr (sizeof(T) == 4) { svst1_u32(svptrue_b32(), bx, sve_u32(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_u32(svptrue_b32(), bx)); }
            else if constexpr (std::is_signed_v<T>) { svst1_s64(svptrue_b64(), bx, sve_s64(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_s64(svptrue_b64(), bx)); }
            else { svst1_u64(svptrue_b64(), bx, sve_u64(x)); for (sizetype i = 0; i < vl; ++i) bx[i] = cpu_scalar_sign(bx[i]); return sve_ret<V>(svld1_u64(svptrue_b64(), bx)); }
        };
        if (vl <= max_stack) { alignas(64) T bx[max_stack]{}; return run(bx); }
        T* bx = static_cast<T*>(std::calloc(vl, sizeof(T)));
        V out = x; if (bx) out = run(bx); std::free(bx); return out;
    }
}

#define RAZE_SVE_MATH_MASK_U(NAME)                                                                            \
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, M mask) noexcept {                                  \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x), mask);                                           \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, M mask, V src) noexcept {                           \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x), src, mask);                                       \
}
#define RAZE_SVE_MATH_MASK_B(NAME)                                                                            \
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, M mask) noexcept {                             \
    return sve_selectz_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), mask);                                        \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>                      \
raze_nodiscard raze_always_inline V NAME(armsve_tag, V x, V y, M mask, V src) noexcept {                      \
    return sve_select_raw<T>(NAME<ISA, T>(armsve_tag{}, x, y), src, mask);                                    \
}

RAZE_SVE_MATH_MASK_U(sin_) RAZE_SVE_MATH_MASK_U(cos_) RAZE_SVE_MATH_MASK_U(tan_) RAZE_SVE_MATH_MASK_U(cot_)
RAZE_SVE_MATH_MASK_U(asin_) RAZE_SVE_MATH_MASK_U(acos_) RAZE_SVE_MATH_MASK_U(atan_)
RAZE_SVE_MATH_MASK_U(exp_) RAZE_SVE_MATH_MASK_U(exp2_) RAZE_SVE_MATH_MASK_U(expm1_)
RAZE_SVE_MATH_MASK_U(log_) RAZE_SVE_MATH_MASK_U(log2_) RAZE_SVE_MATH_MASK_U(log10_) RAZE_SVE_MATH_MASK_U(log1p_)
RAZE_SVE_MATH_MASK_U(sinh_) RAZE_SVE_MATH_MASK_U(cosh_) RAZE_SVE_MATH_MASK_U(tanh_) RAZE_SVE_MATH_MASK_U(cbrt_)
RAZE_SVE_MATH_MASK_U(exp10_) RAZE_SVE_MATH_MASK_U(asinh_) RAZE_SVE_MATH_MASK_U(acosh_) RAZE_SVE_MATH_MASK_U(atanh_)
RAZE_SVE_MATH_MASK_U(erf_) RAZE_SVE_MATH_MASK_U(erfc_) RAZE_SVE_MATH_MASK_U(lgamma_) RAZE_SVE_MATH_MASK_U(tgamma_) RAZE_SVE_MATH_MASK_U(sinc_pi_)
RAZE_SVE_MATH_MASK_B(atan2_) RAZE_SVE_MATH_MASK_B(pow_) RAZE_SVE_MATH_MASK_B(hypot_)
RAZE_SVE_MATH_MASK_B(fmod_) RAZE_SVE_MATH_MASK_B(remainder_) RAZE_SVE_MATH_MASK_B(fdim_)

template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V hypot_(armsve_tag, V x, V y, V z, M mask) noexcept {
    return sve_selectz_raw<T>(hypot_<ISA, T>(armsve_tag{}, x, y, z), mask);
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V hypot_(armsve_tag, V x, V y, V z, M mask, V src) noexcept {
    return sve_select_raw<T>(hypot_<ISA, T>(armsve_tag{}, x, y, z), src, mask);
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V lerp_(armsve_tag, V a, V b, V t, M mask) noexcept {
    return sve_selectz_raw<T>(lerp_<ISA, T>(armsve_tag{}, a, b, t), mask);
}
template <arch::ISA ISA, std::floating_point T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V lerp_(armsve_tag, V a, V b, V t, M mask, V src) noexcept {
    return sve_select_raw<T>(lerp_<ISA, T>(armsve_tag{}, a, b, t), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(armsve_tag, V a, V b, M mask) noexcept {
    return sve_selectz_raw<T>(midpoint_<ISA, T>(armsve_tag{}, a, b), mask);
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(armsve_tag, V a, V b, M mask, V src) noexcept {
    return sve_select_raw<T>(midpoint_<ISA, T>(armsve_tag{}, a, b), src, mask);
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V sign_(armsve_tag, V x, M mask) noexcept {
    return sve_selectz_raw<T>(sign_<ISA, T>(armsve_tag{}, x), mask);
}
template <arch::ISA ISA, arithmetic_type T, sve_any_vec_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline V sign_(armsve_tag, V x, M mask, V src) noexcept {
    return sve_select_raw<T>(sign_<ISA, T>(armsve_tag{}, x), src, mask);
}

template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armsve_tag, V x, M mask) noexcept {
    V s, c;
    sincos_out_<ISA, T>(armsve_tag{}, x, s, c, mask);
    return { s, c };
}
template <arch::ISA ISA, std::floating_point T, sve_intrin_type V, sve_any_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armsve_tag, V x, M mask, V ss, V sc) noexcept {
    V s, c;
    sincos_out_<ISA, T>(armsve_tag{}, x, s, c, mask, ss, sc);
    return { s, c };
}

#undef RAZE_SVE_MATH_MASK_U
#undef RAZE_SVE_MATH_MASK_B

__RAZE_VX_NAMESPACE_END
#endif
#endif
