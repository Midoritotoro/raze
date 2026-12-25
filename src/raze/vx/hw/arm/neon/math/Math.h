#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MATH_MATH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MATH_MATH_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Math.h>
#include <climits>
#include <cmath>
#include <limits>
#include <numbers>
#include <utility>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T> using nm_vec_t = std::conditional_t<sizeof(T) == 4, float32x4_t, float64x2_t>;
template <std::floating_point T> using nm_ivec_t = std::conditional_t<sizeof(T) == 4, int32x4_t, int64x2_t>;
template <std::floating_point T> using nm_uvec_t = std::conditional_t<sizeof(T) == 4, uint32x4_t, uint64x2_t>;
template <std::floating_point T> using nm_int_t = std::conditional_t<sizeof(T) == 4, i32, i64>;

template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_dup(T v) noexcept { return sizeof(T) == 4 ? vdupq_n_f32(v) : vdupq_n_f64(v); }
template <std::floating_point T> raze_always_inline nm_ivec_t<T> nm_dupi(nm_int_t<T> v) noexcept { if constexpr (sizeof(T) == 4) return vdupq_n_s32(v); else return vdupq_n_s64(v); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_add(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vaddq_f32(a, b); else return vaddq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_sub(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vsubq_f32(a, b); else return vsubq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_mul(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vmulq_f32(a, b); else return vmulq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_div(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vdivq_f32(a, b); else return vdivq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_sqrt(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vsqrtq_f32(a); else return vsqrtq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_abs(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vabsq_f32(a); else return vabsq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_neg(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vnegq_f32(a); else return vnegq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_fma(nm_vec_t<T> a, nm_vec_t<T> b, nm_vec_t<T> c) noexcept { if constexpr (sizeof(T) == 4) return vfmaq_f32(c, a, b); else return vfmaq_f64(c, a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_fnma(nm_vec_t<T> a, nm_vec_t<T> b, nm_vec_t<T> c) noexcept { if constexpr (sizeof(T) == 4) return vfmsq_f32(c, a, b); else return vfmsq_f64(c, a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_fms(nm_vec_t<T> a, nm_vec_t<T> b, nm_vec_t<T> c) noexcept { return nm_fma<T>(a, b, nm_neg<T>(c)); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_rint(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vrndnq_f32(a); else return vrndnq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_trunc(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vrndq_f32(a); else return vrndq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_floor(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vrndmq_f32(a); else return vrndmq_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_min(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vminq_f32(a, b); else return vminq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_max(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vmaxq_f32(a, b); else return vmaxq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_sel(nm_uvec_t<T> m, nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vbslq_f32(m, a, b); else return vbslq_f64(m, a, b); }
template <std::floating_point T> raze_always_inline nm_ivec_t<T> nm_seli(nm_uvec_t<T> m, nm_ivec_t<T> a, nm_ivec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vbslq_s32(m, a, b); else return vbslq_s64(m, a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_clt(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vcltq_f32(a, b); else return vcltq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_cle(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vcleq_f32(a, b); else return vcleq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_cgt(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vcgtq_f32(a, b); else return vcgtq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_cge(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vcgeq_f32(a, b); else return vcgeq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_ceq(nm_vec_t<T> a, nm_vec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vceqq_f32(a, b); else return vceqq_f64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_mor(nm_uvec_t<T> a, nm_uvec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vorrq_u32(a, b); else return vorrq_u64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_mand(nm_uvec_t<T> a, nm_uvec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vandq_u32(a, b); else return vandq_u64(a, b); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_is_nan(nm_vec_t<T> a) noexcept {
    if constexpr (sizeof(T) == 4) return vmvnq_u32(vceqq_f32(a, a));
    else return vreinterpretq_u64_u32(vmvnq_u32(vreinterpretq_u32_u64(vceqq_f64(a, a))));
}
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_is_inf(nm_vec_t<T> a) noexcept { return nm_ceq<T>(nm_abs<T>(a), nm_dup<T>(std::numeric_limits<T>::infinity())); }
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_is_nf(nm_vec_t<T> a) noexcept { return nm_mor<T>(nm_cge<T>(nm_abs<T>(a), nm_dup<T>(std::numeric_limits<T>::infinity())), nm_is_nan<T>(a)); }
template <std::floating_point T> raze_always_inline bool nm_any(nm_uvec_t<T> m) noexcept { return vmaxvq_u32(vreinterpretq_u32_u8(neon_u8(m))) != 0; }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_xor_sign(nm_vec_t<T> a, nm_uvec_t<T> s) noexcept {
    if constexpr (sizeof(T) == 4) return vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(a), s));
    else return vreinterpretq_f64_u64(veorq_u64(vreinterpretq_u64_f64(a), s));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_or_sign(nm_vec_t<T> a, nm_vec_t<T> sgn) noexcept {
    if constexpr (sizeof(T) == 4) return vreinterpretq_f32_u32(vorrq_u32(vreinterpretq_u32_f32(a), vandq_u32(vreinterpretq_u32_f32(sgn), vdupq_n_u32(0x80000000u))));
    else return vreinterpretq_f64_u64(vorrq_u64(vreinterpretq_u64_f64(a), vandq_u64(vreinterpretq_u64_f64(sgn), vdupq_n_u64(0x8000000000000000ull))));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_xor_sign_of(nm_vec_t<T> a, nm_vec_t<T> sgn) noexcept {
    if constexpr (sizeof(T) == 4) return vreinterpretq_f32_u32(veorq_u32(vreinterpretq_u32_f32(a), vandq_u32(vreinterpretq_u32_f32(sgn), vdupq_n_u32(0x80000000u))));
    else return vreinterpretq_f64_u64(veorq_u64(vreinterpretq_u64_f64(a), vandq_u64(vreinterpretq_u64_f64(sgn), vdupq_n_u64(0x8000000000000000ull))));
}
template <std::floating_point T> raze_always_inline nm_ivec_t<T> nm_cvt_to_i(nm_vec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vcvtnq_s32_f32(a); else return vcvtnq_s64_f64(a); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_cvt_to_f(nm_ivec_t<T> a) noexcept { if constexpr (sizeof(T) == 4) return vcvtq_f32_s32(a); else return vcvtq_f64_s64(a); }
template <std::floating_point T> raze_always_inline nm_ivec_t<T> nm_iadd(nm_ivec_t<T> a, nm_ivec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vaddq_s32(a, b); else return vaddq_s64(a, b); }
template <std::floating_point T> raze_always_inline nm_ivec_t<T> nm_isub(nm_ivec_t<T> a, nm_ivec_t<T> b) noexcept { if constexpr (sizeof(T) == 4) return vsubq_s32(a, b); else return vsubq_s64(a, b); }
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_pow2i(nm_ivec_t<T> k) noexcept {
    if constexpr (sizeof(T) == 4) return vreinterpretq_f32_s32(vshlq_n_s32(vaddq_s32(k, vdupq_n_s32(127)), 23));
    else return vreinterpretq_f64_s64(vshlq_n_s64(vaddq_s64(k, vdupq_n_s64(1023)), 52));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_ldexp(nm_vec_t<T> x, nm_ivec_t<T> k) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto k1 = vshrq_n_s32(k, 1), k2 = vsubq_s32(k, k1);
        return vmulq_f32(vmulq_f32(x, nm_pow2i<T>(k1)), nm_pow2i<T>(k2));
    }
    else {
        const auto k1 = vshrq_n_s64(k, 1), k2 = vsubq_s64(k, k1);
        return vmulq_f64(vmulq_f64(x, nm_pow2i<T>(k1)), nm_pow2i<T>(k2));
    }
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_norm_pos_fast(nm_vec_t<T> x, nm_ivec_t<T>& exp_out) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto xb = vreinterpretq_s32_f32(x);
        exp_out = vsubq_s32(vreinterpretq_s32_u32(vshrq_n_u32(vreinterpretq_u32_s32(xb), 23)), vdupq_n_s32(127));
        return vreinterpretq_f32_s32(vorrq_s32(vandq_s32(xb, vdupq_n_s32(0x007FFFFF)), vdupq_n_s32(0x3F800000)));
    }
    else {
        const auto xb = vreinterpretq_s64_f64(x);
        exp_out = vsubq_s64(vreinterpretq_s64_u64(vshrq_n_u64(vreinterpretq_u64_s64(xb), 52)), vdupq_n_s64(1023));
        return vreinterpretq_f64_s64(vorrq_s64(vandq_s64(xb, vdupq_n_s64(0x000FFFFFFFFFFFFFLL)), vdupq_n_s64(0x3FF0000000000000LL)));
    }
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_norm_pos(nm_vec_t<T> x, nm_ivec_t<T>& exp_out) noexcept {
    if constexpr (sizeof(T) == 4) {
        const auto is_sub = vcltq_f32(x, vdupq_n_f32(1.17549435e-38f));
        const auto xs = vbslq_f32(is_sub, vmulq_f32(x, vdupq_n_f32(16777216.0f)), x);
        const auto xb = vreinterpretq_s32_f32(xs);
        const auto raw_e = vsubq_s32(vreinterpretq_s32_u32(vshrq_n_u32(vreinterpretq_u32_s32(xb), 23)), vdupq_n_s32(127));
        exp_out = vbslq_s32(is_sub, vsubq_s32(raw_e, vdupq_n_s32(24)), raw_e);
        return vreinterpretq_f32_s32(vorrq_s32(vandq_s32(xb, vdupq_n_s32(0x007FFFFF)), vdupq_n_s32(0x3F800000)));
    }
    else {
        const auto is_sub = vcltq_f64(x, vdupq_n_f64(2.2250738585072014e-308));
        const auto xs = vbslq_f64(is_sub, vmulq_f64(x, vdupq_n_f64(18014398509481984.0)), x);
        const auto xb = vreinterpretq_s64_f64(xs);
        const auto raw_e = vsubq_s64(vreinterpretq_s64_u64(vshrq_n_u64(vreinterpretq_u64_s64(xb), 52)), vdupq_n_s64(1023));
        exp_out = vbslq_s64(is_sub, vsubq_s64(raw_e, vdupq_n_s64(54)), raw_e);
        return vreinterpretq_f64_s64(vorrq_s64(vandq_s64(xb, vdupq_n_s64(0x000FFFFFFFFFFFFFLL)), vdupq_n_s64(0x3FF0000000000000LL)));
    }
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_horner(nm_vec_t<T>, T c0) noexcept { return nm_dup<T>(c0); }
template <std::floating_point T, class ... Rest>
raze_always_inline nm_vec_t<T> nm_horner(nm_vec_t<T> x, T c0, Rest ... rest) noexcept {
    return nm_fma<T>(nm_horner<T>(x, rest...), x, nm_dup<T>(c0));
}
template <std::floating_point T, class Fn>
raze_always_inline nm_vec_t<T> nm_slow(nm_vec_t<T> x, nm_vec_t<T> r, nm_uvec_t<T> m, Fn fn) noexcept {
    if (nm_any<T>(m)) [[unlikely]] {
        constexpr sizetype N = 16 / sizeof(T);
        alignas(16) T bx[N], br[N];
        alignas(16) std::conditional_t<sizeof(T) == 4, u32, u64> bm[N];
        if constexpr (sizeof(T) == 4) { vst1q_f32(bx, x); vst1q_f32(br, r); vst1q_u32(bm, m); }
        else { vst1q_f64(bx, x); vst1q_f64(br, r); vst1q_u64(bm, m); }
        for (sizetype i = 0; i < N; ++i) if (bm[i]) br[i] = static_cast<T>(fn(bx[i]));
        if constexpr (sizeof(T) == 4) return vld1q_f32(br);
        else return vld1q_f64(br);
    }
    return r;
}
template <std::floating_point T, class Fn>
raze_always_inline nm_vec_t<T> nm_slow_bin(nm_vec_t<T> x, nm_vec_t<T> y, nm_vec_t<T> r, nm_uvec_t<T> m, Fn fn) noexcept {
    if (nm_any<T>(m)) [[unlikely]] {
        constexpr sizetype N = 16 / sizeof(T);
        alignas(16) T bx[N], by[N], br[N];
        alignas(16) std::conditional_t<sizeof(T) == 4, u32, u64> bm[N];
        if constexpr (sizeof(T) == 4) { vst1q_f32(bx, x); vst1q_f32(by, y); vst1q_f32(br, r); vst1q_u32(bm, m); }
        else { vst1q_f64(bx, x); vst1q_f64(by, y); vst1q_f64(br, r); vst1q_u64(bm, m); }
        for (sizetype i = 0; i < N; ++i) if (bm[i]) br[i] = static_cast<T>(fn(bx[i], by[i]));
        if constexpr (sizeof(T) == 4) return vld1q_f32(br);
        else return vld1q_f64(br);
    }
    return r;
}

template <std::floating_point T>
raze_always_inline std::pair<nm_vec_t<T>, nm_vec_t<T>> nm_sincos_reduced(nm_vec_t<T> r) noexcept {
    const auto r2 = nm_mul<T>(r, r), r3 = nm_mul<T>(r2, r);
    if constexpr (sizeof(T) == 4) {
        const auto sp = nm_horner<T>(r2, -0x1.555556p-3f, 0x1.111112p-7f, -0x1.a01a02p-13f, 0x1.71de3ap-19f);
        const auto cp = nm_horner<T>(r2, 0x1.555556p-5f, -0x1.6c16c2p-10f, 0x1.a01a02p-16f, -0x1.27e4fcp-22f);
        return { nm_fma<T>(sp, r3, r), nm_fma<T>(cp, nm_mul<T>(r2, r2), nm_fnma<T>(nm_dup<T>(0.5f), r2, nm_dup<T>(1.0f))) };
    }
    else {
        const auto sp = nm_horner<T>(r2, -0x1.5555555555555p-3, 0x1.1111111111111p-7, -0x1.a01a01a01a01ap-13,
            0x1.71de3a556c734p-19, -0x1.ae64567f544e4p-26, 0x1.6124613a86d09p-33,
            -0x1.ae7f3e733b81fp-41, 0x1.952c77030ad4ap-49);
        const auto cp = nm_horner<T>(r2, 0x1.5555555555555p-5, -0x1.6c16c16c16c17p-10, 0x1.a01a01a01a01ap-16,
            -0x1.27e4fb7789f5cp-22, 0x1.1eed8eff8d898p-29, -0x1.93974a8c07c9dp-37,
            0x1.ae7f3e733b81fp-45);
        return { nm_fma<T>(sp, r3, r), nm_fma<T>(cp, nm_mul<T>(r2, r2), nm_fnma<T>(nm_dup<T>(0.5), r2, nm_dup<T>(1.0))) };
    }
}

template <std::floating_point T>
raze_always_inline std::pair<nm_vec_t<T>, nm_vec_t<T>> nm_sincospi_reduced(nm_vec_t<T> r) noexcept {
    const auto r2 = nm_mul<T>(r, r), r3 = nm_mul<T>(r2, r), r4 = nm_mul<T>(r2, r2);
    if constexpr (sizeof(T) == 4) {
        const auto sp = nm_horner<T>(r2, -0x1.4abbcep+2f, 0x1.466bc6p+1f, -0x1.32d2ccp-1f, 0x1.507834p-4f);
        const auto cp = nm_horner<T>(r2, 0x1.03c1fp+2f, -0x1.55d3c8p+0f, 0x1.e1f506p-3f, -0x1.a6d1f2p-6f);
        return { nm_fma<T>(sp, r3, nm_fma<T>(r, nm_dup<T>(-0x1.5777a6p-12f), nm_mul<T>(r, nm_dup<T>(0x1.922000p+1f)))),
                 nm_fma<T>(cp, r4, nm_fnma<T>(nm_dup<T>(0x1.3bd3ccp+2f), r2, nm_dup<T>(1.0f))) };
    }
    else {
        const auto sp = nm_horner<T>(r2, -0x1.4abbce625be52p+2, 0x1.466bc6775aae1p+1, -0x1.32d2cce62bd84p-1,
            0x1.50783487ee77fp-4, -0x1.e3074fde8871cp-8, 0x1.e8f434d018d5fp-12,
            -0x1.6fadb9f155740p-16, 0x1.aaec32af93355p-21);
        const auto cp = nm_horner<T>(r2, 0x1.03c1f081b5ac3p+2, -0x1.55d3c7e3cbff9p+0, 0x1.e1f506891bab8p-3,
            -0x1.a6d1f2a204a89p-6, 0x1.f9d38a3763cbep-10, -0x1.b6e24f44b128bp-14,
            0x1.20c62c2f2d7f1p-18, -0x1.2a0c591af8310p-23);
        return { nm_fma<T>(sp, r3, nm_fma<T>(r, nm_dup<T>(0x1.10b4611a62633p-27), nm_mul<T>(r, nm_dup<T>(0x1.921fb54000000p+1)))),
                 nm_fma<T>(cp, r4, nm_fnma<T>(nm_dup<T>(0x1.3bd3cc9be45dep+2), r2, nm_dup<T>(1.0))) };
    }
}

template <std::floating_point T>
raze_always_inline void nm_trig_reduce(nm_vec_t<T> x, nm_vec_t<T>& r, nm_ivec_t<T>& qi) noexcept {
    constexpr T inv_pio2 = sizeof(T) == 4 ? T(0x1.45f306p-1f) : T(0x1.45f306dc9c883p-1);
    const auto q = nm_rint<T>(nm_mul<T>(x, nm_dup<T>(inv_pio2)));
    qi = nm_cvt_to_i<T>(q);
    if constexpr (sizeof(T) == 4) {
        r = nm_fnma<T>(q, nm_dup<T>(0x1.92p+0f), x);
        r = nm_fnma<T>(q, nm_dup<T>(0x1.fb4p-12f), r);
        r = nm_fnma<T>(q, nm_dup<T>(0x1.4442d2p-24f), r);
    }
    else {
        r = nm_fnma<T>(q, nm_dup<T>(0x1.921fb54400000p+0), x);
        r = nm_fnma<T>(q, nm_dup<T>(0x1.0b46118000000p-34), r);
        r = nm_fnma<T>(q, nm_dup<T>(0x1.313198a2e0370p-61), r);
    }
}

template <std::floating_point T>
raze_always_inline void nm_trigpi_reduce(nm_vec_t<T> x, nm_vec_t<T>& r, nm_ivec_t<T>& qi) noexcept {
    const auto q = nm_rint<T>(nm_mul<T>(x, nm_dup<T>(T(2))));
    qi = nm_cvt_to_i<T>(q);
    r = nm_fnma<T>(q, nm_dup<T>(T(0.5)), x);
}

template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_q_odd(nm_ivec_t<T> qi) noexcept {
    if constexpr (sizeof(T) == 4) return vceqq_u32(vandq_u32(vreinterpretq_u32_s32(qi), vdupq_n_u32(1u)), vdupq_n_u32(1u));
    else return vceqq_u64(vandq_u64(vreinterpretq_u64_s64(qi), vdupq_n_u64(1ull)), vdupq_n_u64(1ull));
}
template <std::floating_point T> raze_always_inline nm_uvec_t<T> nm_q_sign(nm_ivec_t<T> qi) noexcept {
    if constexpr (sizeof(T) == 4) return vandq_u32(vshlq_n_u32(vreinterpretq_u32_s32(qi), 30), vdupq_n_u32(0x80000000u));
    else return vandq_u64(vshlq_n_u64(vreinterpretq_u64_s64(qi), 62), vdupq_n_u64(0x8000000000000000ull));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_exp_tail(nm_vec_t<T> r) noexcept {
    const auto r2 = nm_mul<T>(r, r);
    if constexpr (sizeof(T) == 4)
        return nm_mul<T>(r2, nm_horner<T>(r, 0x1.000000p-1f, 0x1.555556p-3f, 0x1.5554ecp-5f, 0x1.1112e2p-7f, 0x1.6c16b8p-10f, 0x1.a01a02p-13f));
    else
        return nm_mul<T>(r2, nm_horner<T>(r, 0x1.0000000000000p-1, 0x1.5555555555555p-3, 0x1.5555555555555p-5,
            0x1.1111111111111p-7, 0x1.6c16c16c16c17p-10, 0x1.a01a01a01a01ap-13,
            0x1.a01a01a01a01ap-16, 0x1.71de3a556c734p-19, 0x1.27e4fb7789f5cp-22,
            0x1.ae64567f544e4p-26, 0x1.1eed8eff8d898p-29, 0x1.6124613a86d09p-33, 0x1.93974a8c07c9dp-37));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_log_poly_tail(nm_vec_t<T> u) noexcept {
    const auto u2 = nm_mul<T>(u, u), u3 = nm_mul<T>(u2, u);
    if constexpr (sizeof(T) == 4)
        return nm_mul<T>(u3, nm_horner<T>(u2, 0x1.555556p-1f, 0x1.99999ap-2f, 0x1.249249p-2f, 0x1.c71c72p-3f));
    else
        return nm_mul<T>(u3, nm_horner<T>(u2, 0x1.5555555555555p-1, 0x1.999999999999ap-2, 0x1.2492492492492p-2,
            0x1.c71c71c71c71cp-3, 0x1.745d1745d1746p-3, 0x1.3b13b13b13b14p-3,
            0x1.1111111111111p-3, 0x1.e1e1e1e1e1e1ep-4, 0x1.af286bca1af28p-4,
            0x1.8618618618618p-4, 0x1.642c8590b2164p-4, 0x1.47ae147ae147bp-4));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_log_series(nm_vec_t<T> u) noexcept {
    return nm_add<T>(nm_add<T>(u, u), nm_log_poly_tail<T>(u));
}
template <std::floating_point T, bool Fast = false>
raze_always_inline void nm_log_core(nm_vec_t<T> x, nm_vec_t<T>& ef, nm_vec_t<T>& log_m) noexcept {
    constexpr T sqrt2 = sizeof(T) == 4 ? T(0x1.6a09e6p+0f) : T(0x1.6a09e667f3bcdp+0);
    nm_ivec_t<T> ei;
    auto m = Fast ? nm_norm_pos_fast<T>(x, ei) : nm_norm_pos<T>(x, ei);
    const auto big = nm_cgt<T>(m, nm_dup<T>(sqrt2));
    m = nm_sel<T>(big, nm_mul<T>(m, nm_dup<T>(T(0.5))), m);
    ef = nm_cvt_to_f<T>(ei);
    ef = nm_sel<T>(big, nm_add<T>(ef, nm_dup<T>(T(1))), ef);
    const auto one = nm_dup<T>(T(1));
    log_m = nm_log_series<T>(nm_div<T>(nm_sub<T>(m, one), nm_add<T>(m, one)));
}
template <std::floating_point T>
raze_always_inline void nm_log_hilo(nm_vec_t<T> x, nm_vec_t<T>& hi, nm_vec_t<T>& lo) noexcept {
    constexpr T sqrt2 = sizeof(T) == 4 ? T(0x1.6a09e6p+0f) : T(0x1.6a09e667f3bcdp+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    nm_ivec_t<T> ei;
    auto m = nm_norm_pos<T>(x, ei);
    const auto big = nm_cgt<T>(m, nm_dup<T>(sqrt2));
    m = nm_sel<T>(big, nm_mul<T>(m, nm_dup<T>(T(0.5))), m);
    auto ef = nm_cvt_to_f<T>(ei);
    ef = nm_sel<T>(big, nm_add<T>(ef, nm_dup<T>(T(1))), ef);
    const auto one = nm_dup<T>(T(1));
    const auto num = nm_sub<T>(m, one), den = nm_add<T>(m, one);
    const auto u = nm_div<T>(num, den);
    const auto p = nm_mul<T>(u, den);
    const auto u_err = nm_div<T>(nm_sub<T>(nm_sub<T>(num, p), nm_fms<T>(u, den, p)), den);
    const auto two_u = nm_add<T>(u, u);
    const auto lm_lo = nm_add<T>(nm_add<T>(u_err, u_err), nm_log_poly_tail<T>(u));
    const auto e_hi = nm_mul<T>(ef, nm_dup<T>(ln2_hi)), e_lo = nm_mul<T>(ef, nm_dup<T>(ln2_lo));
    const auto s = nm_add<T>(e_hi, two_u), v = nm_sub<T>(s, e_hi);
    const auto e_s = nm_add<T>(nm_sub<T>(e_hi, nm_sub<T>(s, v)), nm_sub<T>(two_u, v));
    const auto lo_sum = nm_add<T>(nm_add<T>(e_s, lm_lo), e_lo);
    hi = nm_add<T>(s, lo_sum);
    lo = nm_sub<T>(lo_sum, nm_sub<T>(hi, s));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_log_specials(nm_vec_t<T> x, nm_vec_t<T> res) noexcept {
    const auto zero = nm_dup<T>(T(0)), inf = nm_dup<T>(std::numeric_limits<T>::infinity()), nan = nm_dup<T>(std::numeric_limits<T>::quiet_NaN());
    res = nm_sel<T>(nm_ceq<T>(x, inf), inf, res);
    res = nm_sel<T>(nm_ceq<T>(x, zero), nm_neg<T>(inf), res);
    res = nm_sel<T>(nm_clt<T>(x, zero), nan, res);
    return nm_sel<T>(nm_is_nan<T>(x), x, res);
}

// --- Trig & TrigPi ---
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V sin_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trig_reduce<T>(vx, r, qi);
    auto [sr, cr] = nm_sincos_reduced<T>(r);
    auto res = nm_xor_sign<T>(nm_sel<T>(nm_q_odd<T>(qi), cr, sr), nm_q_sign<T>(qi));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    return as<V>(nm_slow<T>(vx, res, nm_mor<T>(nm_cgt<T>(nm_abs<T>(vx), nm_dup<T>(mf)), nm_is_nan<T>(vx)), [](T v){ return std::sin(v); }));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V cos_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trig_reduce<T>(vx, r, qi);
    auto [sr, cr] = nm_sincos_reduced<T>(r);
    auto res = nm_xor_sign<T>(nm_sel<T>(nm_q_odd<T>(qi), sr, cr), nm_q_sign<T>(nm_iadd<T>(qi, nm_dupi<T>(1))));
    if constexpr (Fast) return as<V>(res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    return as<V>(nm_slow<T>(vx, res, nm_mor<T>(nm_cgt<T>(nm_abs<T>(vx), nm_dup<T>(mf)), nm_is_nan<T>(vx)), [](T v){ return std::cos(v); }));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trig_reduce<T>(vx, r, qi);
    auto [sr, cr] = nm_sincos_reduced<T>(r);
    const auto sw = nm_q_odd<T>(qi);
    auto s = nm_xor_sign<T>(nm_sel<T>(sw, cr, sr), nm_q_sign<T>(qi));
    auto c = nm_xor_sign<T>(nm_sel<T>(sw, sr, cr), nm_q_sign<T>(nm_iadd<T>(qi, nm_dupi<T>(1))));
    if constexpr (Fast) return { as<V>(s), as<V>(c) };
    s = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, s);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    const auto slow = nm_mor<T>(nm_cgt<T>(nm_abs<T>(vx), nm_dup<T>(mf)), nm_is_nan<T>(vx));
    if (nm_any<T>(slow)) [[unlikely]] {
        s = nm_slow<T>(vx, s, slow, [](T v){ return std::sin(v); });
        c = nm_slow<T>(vx, c, slow, [](T v){ return std::cos(v); });
    }
    return { as<V>(s), as<V>(c) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V tan_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trig_reduce<T>(vx, r, qi);
    auto [sr, cr] = nm_sincos_reduced<T>(r);
    const auto sw = nm_q_odd<T>(qi);
    auto res = nm_div<T>(nm_sel<T>(sw, nm_neg<T>(cr), sr), nm_sel<T>(sw, sr, cr));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    return as<V>(nm_slow<T>(vx, res, nm_mor<T>(nm_cgt<T>(nm_abs<T>(vx), nm_dup<T>(mf)), nm_is_nan<T>(vx)), [](T v){ return std::tan(v); }));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V cot_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trig_reduce<T>(vx, r, qi);
    auto [sr, cr] = nm_sincos_reduced<T>(r);
    const auto sw = nm_q_odd<T>(qi);
    auto res = nm_div<T>(nm_sel<T>(sw, nm_neg<T>(sr), cr), nm_sel<T>(sw, cr, sr));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), nm_or_sign<T>(nm_dup<T>(std::numeric_limits<T>::infinity()), vx), res);
    constexpr T mf = sizeof(T) == 4 ? T(4096.0f) : T(1.0e7);
    return as<V>(nm_slow<T>(vx, res, nm_mor<T>(nm_cgt<T>(nm_abs<T>(vx), nm_dup<T>(mf)), nm_is_nan<T>(vx)), [](T v){ return cpu_scalar_cot(v); }));
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(armneon_tag, V x) noexcept {
    constexpr T even_lim = sizeof(T) == 4 ? T(0x1.0p24f) : T(0x1.0p53);
    constexpr T int_lim = sizeof(T) == 4 ? T(0x1.0p23f) : T(0x1.0p52);
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), one = nm_dup<T>(T(1)), ax = nm_abs<T>(vx);
    const auto xs = Fast ? ax : nm_sel<T>(nm_cge<T>(ax, nm_dup<T>(int_lim)), zero, ax);
    nm_vec_t<T> r; nm_ivec_t<T> qi; nm_trigpi_reduce<T>(xs, r, qi);
    auto [sr, cr] = nm_sincospi_reduced<T>(r);
    const auto sw = nm_q_odd<T>(qi);
    auto s = nm_xor_sign<T>(nm_sel<T>(sw, cr, sr), nm_q_sign<T>(qi));
    auto c = nm_xor_sign<T>(nm_sel<T>(sw, sr, cr), nm_q_sign<T>(nm_iadd<T>(qi, nm_dupi<T>(1))));
    if constexpr (Fast) return { as<V>(nm_xor_sign_of<T>(s, vx)), as<V>(c) };
    const auto is_int = nm_cge<T>(ax, nm_dup<T>(int_lim)), is_even = nm_cge<T>(ax, nm_dup<T>(even_lim));
    nm_uvec_t<T> odd_int;
    if constexpr (sizeof(T) == 4) odd_int = vceqq_u32(vandq_u32(vreinterpretq_u32_f32(ax), vdupq_n_u32(1u)), vdupq_n_u32(1u));
    else odd_int = vceqq_u64(vandq_u64(vreinterpretq_u64_f64(ax), vdupq_n_u64(1ull)), vdupq_n_u64(1ull));
    const auto int_c = nm_sel<T>(is_even, one, nm_sel<T>(odd_int, nm_neg<T>(one), one));
    s = nm_xor_sign_of<T>(nm_sel<T>(nm_ceq<T>(nm_sel<T>(is_int, zero, s), zero), zero, nm_sel<T>(is_int, zero, s)), vx);
    c = nm_sel<T>(is_int, int_c, nm_sel<T>(nm_ceq<T>(c, zero), zero, c));
    const auto nf = nm_is_nf<T>(ax), nan = nm_dup<T>(std::numeric_limits<T>::quiet_NaN());
    return { as<V>(nm_sel<T>(nf, nan, s)), as<V>(nm_sel<T>(nf, nan, c)) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V sinpi_(armneon_tag, V x) noexcept { return sincospi_<ISA, T, Fast>(armneon_tag{}, x).first; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V cospi_(armneon_tag, V x) noexcept { return sincospi_<ISA, T, Fast>(armneon_tag{}, x).second; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V tanpi_(armneon_tag, V x) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(armneon_tag{}, x);
    const auto vs = as<nm_vec_t<T>>(s), vc = as<nm_vec_t<T>>(c), res = nm_div<T>(vs, vc);
    if constexpr (Fast) return as<V>(res);
    return as<V>(nm_sel<T>(nm_ceq<T>(vc, nm_dup<T>(T(0))), nm_or_sign<T>(nm_dup<T>(std::numeric_limits<T>::infinity()), vs), res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V sinc_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx), x2 = nm_mul<T>(vx, vx);
    constexpr T pi = sizeof(T) == 4 ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
    constexpr T pi2_6 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 6.0L);
    constexpr T pi4_120 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 120.0L);
    const auto sm = nm_fnma<T>(x2, nm_fnma<T>(x2, nm_dup<T>(pi4_120), nm_dup<T>(pi2_6)), one);
    const auto xs = nm_sel<T>(nm_ceq<T>(a, nm_dup<T>(T(0))), one, vx);
    auto res = nm_div<T>(as<nm_vec_t<T>>(sinpi_<ISA, T, Fast>(armneon_tag{}, as<V>(xs))), nm_mul<T>(xs, nm_dup<T>(pi)));
    res = nm_sel<T>(nm_clt<T>(a, nm_dup<T>(sizeof(T) == 4 ? T(1e-3f) : T(1e-4))), sm, res);
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_is_inf<T>(a), nm_dup<T>(T(0)), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V sinc_pi_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx), x2 = nm_mul<T>(vx, vx);
    const auto sm = nm_fnma<T>(x2, nm_fnma<T>(x2, nm_dup<T>(T(1.0 / 120.0)), nm_dup<T>(T(1.0 / 6.0))), one);
    const auto xs = nm_sel<T>(nm_ceq<T>(a, nm_dup<T>(T(0))), one, vx);
    auto res = nm_div<T>(as<nm_vec_t<T>>(sin_<ISA, T, Fast>(armneon_tag{}, as<V>(xs))), xs);
    res = nm_sel<T>(nm_clt<T>(a, nm_dup<T>(sizeof(T) == 4 ? T(1e-3f) : T(1e-4))), sm, res);
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_is_inf<T>(a), nm_dup<T>(T(0)), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V deg2rad_(armneon_tag, V x) noexcept { return as<V>(nm_mul<T>(as<nm_vec_t<T>>(x), nm_dup<T>(static_cast<T>(std::numbers::pi_v<long double> / 180.0L)))); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V rad2deg_(armneon_tag, V x) noexcept { return as<V>(nm_mul<T>(as<nm_vec_t<T>>(x), nm_dup<T>(static_cast<T>(180.0L / std::numbers::pi_v<long double>)))); }

// --- Exp / Log ---
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V exp_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    constexpr T ovf = sizeof(T) == 4 ? T(88.722839355f) : T(709.78271289338397);
    constexpr T udf = sizeof(T) == 4 ? T(-103.972076416f) : T(-745.13321910194122);
    const auto xc = Fast ? vx : nm_min<T>(nm_max<T>(vx, nm_dup<T>(udf - T(1))), nm_dup<T>(ovf + T(1)));
    const auto kf = nm_rint<T>(nm_mul<T>(xc, nm_dup<T>(log2e)));
    auto r = nm_fnma<T>(kf, nm_dup<T>(ln2_hi), xc);
    r = nm_fnma<T>(kf, nm_dup<T>(ln2_lo), r);
    auto res = nm_ldexp<T>(nm_add<T>(nm_dup<T>(T(1)), nm_add<T>(r, nm_exp_tail<T>(r))), nm_cvt_to_i<T>(kf));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cgt<T>(vx, nm_dup<T>(ovf)), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(udf)), nm_dup<T>(T(0)), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V exp2_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T ovf = sizeof(T) == 4 ? T(128.0f) : T(1024.0);
    constexpr T udf = sizeof(T) == 4 ? T(-150.0f) : T(-1075.0);
    const auto xc = Fast ? vx : nm_min<T>(nm_max<T>(vx, nm_dup<T>(udf)), nm_dup<T>(ovf));
    const auto kf = nm_rint<T>(xc);
    const auto r = nm_mul<T>(nm_sub<T>(xc, kf), nm_dup<T>(ln2));
    auto res = nm_ldexp<T>(nm_add<T>(nm_dup<T>(T(1)), nm_add<T>(r, nm_exp_tail<T>(r))), nm_cvt_to_i<T>(kf));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cge<T>(vx, nm_dup<T>(ovf)), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_cle<T>(vx, nm_dup<T>(udf)), nm_dup<T>(T(0)), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V expm1_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    constexpr T ovf = sizeof(T) == 4 ? T(88.722839355f) : T(709.78271289338397);
    constexpr T udf = sizeof(T) == 4 ? T(-18.0f) : T(-38.0);
    const auto xc = Fast ? vx : nm_min<T>(nm_max<T>(vx, nm_dup<T>(udf - T(1))), nm_dup<T>(ovf + T(1)));
    const auto kf = nm_rint<T>(nm_mul<T>(xc, nm_dup<T>(log2e)));
    auto r = nm_fnma<T>(kf, nm_dup<T>(ln2_hi), xc);
    r = nm_fnma<T>(kf, nm_dup<T>(ln2_lo), r);
    const auto q = nm_add<T>(r, nm_exp_tail<T>(r));
    const auto s = nm_ldexp<T>(nm_dup<T>(T(1)), nm_cvt_to_i<T>(kf));
    auto res = nm_sel<T>(nm_ceq<T>(kf, nm_dup<T>(T(0))), q, nm_fma<T>(s, q, nm_sub<T>(s, nm_dup<T>(T(1)))));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cgt<T>(vx, nm_dup<T>(ovf)), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(udf)), nm_dup<T>(T(-1)), res);
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V exp10_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T log2_10 = sizeof(T) == 4 ? T(0x1.a934f0p+1f) : T(0x1.a934f0979a371p+1);
    constexpr T l10_2_hi = sizeof(T) == 4 ? T(0x1.344000p-2f) : T(0x1.3441350000000p-2);
    constexpr T l10_2_lo = sizeof(T) == 4 ? T(0x1.3509f8p-18f) : T(0x1.3ef3fde623e25p-31);
    constexpr T ln10_hi = sizeof(T) == 4 ? T(0x1.268000p+1f) : T(0x1.26bb1b8000000p+1);
    constexpr T ln10_lo = sizeof(T) == 4 ? T(0x1.d8dddap-10f) : T(0x1.daaa8ac16ea57p-26);
    constexpr T ovf = sizeof(T) == 4 ? T(38.531841f) : T(308.2547155599167);
    constexpr T udf = sizeof(T) == 4 ? T(-45.154499f) : T(-323.6072453387798);
    const auto xc = Fast ? vx : nm_min<T>(nm_max<T>(vx, nm_dup<T>(udf - T(1))), nm_dup<T>(ovf + T(1)));
    const auto kf = nm_rint<T>(nm_mul<T>(xc, nm_dup<T>(log2_10)));
    auto f = nm_fnma<T>(kf, nm_dup<T>(l10_2_hi), xc);
    f = nm_fnma<T>(kf, nm_dup<T>(l10_2_lo), f);
    const auto r = nm_fma<T>(f, nm_dup<T>(ln10_lo), nm_mul<T>(f, nm_dup<T>(ln10_hi)));
    auto res = nm_ldexp<T>(nm_add<T>(nm_dup<T>(T(1)), nm_add<T>(r, nm_exp_tail<T>(r))), nm_cvt_to_i<T>(kf));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cgt<T>(vx, nm_dup<T>(ovf)), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(udf)), nm_dup<T>(T(0)), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V log_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    nm_vec_t<T> ef, lm; nm_log_core<T, Fast>(vx, ef, lm);
    const auto res = nm_fma<T>(ef, nm_dup<T>(ln2_hi), nm_fma<T>(ef, nm_dup<T>(ln2_lo), lm));
    if constexpr (Fast) return as<V>(res);
    return as<V>(nm_log_specials<T>(vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V log2_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    nm_vec_t<T> ef, lm; nm_log_core<T, Fast>(vx, ef, lm);
    const auto res = nm_fma<T>(lm, nm_dup<T>(log2e), ef);
    if constexpr (Fast) return as<V>(res);
    return as<V>(nm_log_specials<T>(vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V log10_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    constexpr T l10_hi = sizeof(T) == 4 ? T(0x1.344000p-2f) : T(0x1.34413509f0000p-2);
    constexpr T l10_lo = sizeof(T) == 4 ? T(0x1.3509f8p-18f) : T(0x1.e7fbcc47c4acdp-40);
    constexpr T log10e = sizeof(T) == 4 ? T(0x1.bcb7b2p-2f) : T(0x1.bcb7b1526e50ep-2);
    nm_vec_t<T> ef, lm; nm_log_core<T, Fast>(vx, ef, lm);
    const auto res = nm_fma<T>(ef, nm_dup<T>(l10_hi), nm_fma<T>(ef, nm_dup<T>(l10_lo), nm_mul<T>(lm, nm_dup<T>(log10e))));
    if constexpr (Fast) return as<V>(res);
    return as<V>(nm_log_specials<T>(vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V log1p_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1));
    const auto sm = nm_log_series<T>(nm_div<T>(vx, nm_add<T>(nm_dup<T>(T(2)), vx)));
    const auto u = nm_add<T>(one, vx);
    const auto c = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(T(1.0e8))), nm_sub<T>(nm_sub<T>(u, one), vx), nm_dup<T>(T(0)));
    const auto corr = nm_sel<T>(nm_cgt<T>(u, nm_dup<T>(T(0))), nm_div<T>(c, u), nm_dup<T>(T(0)));
    const auto lg = nm_sub<T>(as<nm_vec_t<T>>(log_<ISA, T, Fast>(armneon_tag{}, as<V>(u))), corr);
    auto res = nm_sel<T>(nm_cle<T>(nm_abs<T>(vx), nm_dup<T>(T(0.35))), sm, lg);
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}

// --- InvTrig / Hyp / Power ---
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V atan_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx);
    constexpr T tan_pi8 = sizeof(T) == 4 ? T(0.41421356f) : T(0.4142135623730950488);
    constexpr T tan_3pi8 = sizeof(T) == 4 ? T(2.41421356f) : T(2.4142135623730950488);
    constexpr T pio4 = sizeof(T) == 4 ? T(0x1.921fb6p-1f) : T(0x1.921fb54442d18p-1);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    const auto m_mid = nm_cgt<T>(a, nm_dup<T>(tan_pi8)), m_big = nm_cgt<T>(a, nm_dup<T>(tan_3pi8));
    auto z = nm_sel<T>(m_mid, nm_div<T>(nm_sub<T>(a, one), nm_add<T>(a, one)), a);
    auto off = nm_sel<T>(m_mid, nm_dup<T>(pio4), nm_dup<T>(T(0)));
    z = nm_sel<T>(m_big, nm_neg<T>(nm_div<T>(one, a)), z);
    off = nm_sel<T>(m_big, nm_dup<T>(pio2), off);
    const auto z2 = nm_mul<T>(z, z), z3 = nm_mul<T>(z2, z);
    nm_vec_t<T> poly;
    if constexpr (sizeof(T) == 4)
        poly = nm_fma<T>(nm_horner<T>(z2, -0x1.555556p-2f, 0x1.99999ap-3f, -0x1.24924ap-3f, 0x1.c71c72p-4f,
            -0x1.745d18p-4f, 0x1.3b13b2p-4f, -0x1.111112p-4f, 0x1.e1e1e2p-5f), z3, z);
    else
        poly = nm_fma<T>(nm_horner<T>(z2, -0x1.5555555555555p-2, 0x1.999999999999ap-3, -0x1.2492492492492p-3,
            0x1.c71c71c71c71cp-4, -0x1.745d1745d1746p-4, 0x1.3b13b13b13b14p-4,
            -0x1.1111111111111p-4, 0x1.e1e1e1e1e1e1ep-5, -0x1.af286bca1af28p-5,
            0x1.8618618618618p-5, -0x1.642c8590b2164p-5, 0x1.47ae147ae147bp-5,
            -0x1.2f684bda12f68p-5, 0x1.1a7b9611a7b96p-5, -0x1.0842108421084p-5,
            0x1.f07c1f07c1f08p-6, -0x1.d41d41d41d41dp-6, 0x1.bacf914c1bad0p-6,
            -0x1.a41a41a41a41ap-6, 0x1.8f9c18f9c18fap-6), z3, z);
    auto res = nm_add<T>(off, poly);
    if constexpr (Fast) return as<V>(nm_or_sign<T>(res, vx));
    res = nm_sel<T>(nm_is_inf<T>(a), nm_dup<T>(pio2), res);
    res = nm_sel<T>(nm_ceq<T>(a, nm_dup<T>(T(0))), a, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_or_sign<T>(res, vx)));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V atan2_(armneon_tag, V y, V x) noexcept {
    const auto vy = as<nm_vec_t<T>>(y), vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0));
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    constexpr T pi = sizeof(T) == 4 ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
    const auto ay = nm_abs<T>(vy), ax = nm_abs<T>(vx), sw = nm_cgt<T>(ay, ax);
    auto r = as<nm_vec_t<T>>(atan_<ISA, T, Fast>(armneon_tag{}, as<V>(nm_div<T>(nm_sel<T>(sw, ax, ay), nm_sel<T>(sw, ay, ax)))));
    r = nm_sel<T>(sw, nm_sub<T>(nm_dup<T>(pio2), r), r);
    r = nm_or_sign<T>(nm_sel<T>(nm_clt<T>(vx, zero), nm_sub<T>(nm_dup<T>(pi), r), r), vy);
    if constexpr (Fast) return as<V>(r);
    const auto slow = nm_mor<T>(nm_mor<T>(nm_ceq<T>(vx, zero), nm_ceq<T>(vy, zero)), nm_mor<T>(nm_is_nf<T>(vx), nm_is_nf<T>(vy)));
    return as<V>(nm_slow_bin<T>(vy, vx, r, slow, [](T a, T b){ return std::atan2(a, b); }));
}
template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_asin_poly(nm_vec_t<T> s, nm_vec_t<T> z) noexcept {
    const auto sz = nm_mul<T>(s, z);
    if constexpr (sizeof(T) == 4)
        return nm_fma<T>(nm_horner<T>(z, 0x1.555556p-3f, 0x1.333334p-4f, 0x1.6db6dcp-5f,
            0x1.f1c71cp-6f, 0x1.6e8ba2p-6f, 0x1.1c4ec4p-6f, 0x1.c9999ap-7f,
            0x1.7a8788p-7f, 0x1.3fde50p-7f, 0x1.12ef3cp-7f, 0x1.df3bd4p-8f), sz, s);
    else {
        const auto z2 = nm_mul<T>(z, z);
        const auto pe = nm_horner<T>(z2, 0x1.5555555555555p-3, 0x1.6db6db6db6db7p-5, 0x1.6e8ba2e8ba2e9p-6,
            0x1.c99999999999ap-7, 0x1.3fde50d79435ep-7, 0x1.df3bd37a6f4dfp-8,
            0x1.782dda12f684cp-8, 0x1.31683bdef7bdfp-8, 0x1.fcaf8fb6db6dbp-9,
            0x1.b026f57b13b14p-9, 0x1.750de64d7d05fp-9, 0x1.464c0950f7d47p-9);
        const auto po = nm_horner<T>(z2, 0x1.3333333333333p-4, 0x1.f1c71c71c71c7p-6, 0x1.1c4ec4ec4ec4fp-6,
            0x1.7a87878787878p-7, 0x1.12ef3cf3cf3cfp-7, 0x1.a6863d70a3d71p-8,
            0x1.51ba308d3dcb1p-8, 0x1.15ee9d45d1746p-8, 0x1.d3d2a8e0dd67dp-9,
            0x1.90cb77f60c7cep-9, 0x1.5c5f56efaaaabp-9, 0x1.3275586c5f2f0p-9);
        return nm_fma<T>(nm_fma<T>(po, z, pe), sz, s);
    }
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V asin_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    const auto big = nm_cgt<T>(a, nm_dup<T>(T(0.5)));
    const auto z = nm_sel<T>(big, nm_mul<T>(nm_dup<T>(T(0.5)), nm_sub<T>(one, a)), nm_mul<T>(a, a));
    const auto p = nm_asin_poly<T>(nm_sel<T>(big, nm_sqrt<T>(z), a), z);
    auto res = nm_or_sign<T>(nm_sel<T>(big, nm_fnma<T>(nm_dup<T>(T(2)), p, nm_dup<T>(pio2)), p), vx);
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cgt<T>(a, one), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V acos_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx);
    constexpr T pio2 = sizeof(T) == 4 ? T(0x1.921fb6p+0f) : T(0x1.921fb54442d18p+0);
    constexpr T pi = sizeof(T) == 4 ? T(0x1.921fb6p+1f) : T(0x1.921fb54442d18p+1);
    const auto big = nm_cgt<T>(a, nm_dup<T>(T(0.5)));
    const auto z = nm_sel<T>(big, nm_mul<T>(nm_dup<T>(T(0.5)), nm_sub<T>(one, a)), nm_mul<T>(a, a));
    const auto p = nm_asin_poly<T>(nm_sel<T>(big, nm_sqrt<T>(z), a), z);
    const auto two_p = nm_add<T>(p, p);
    auto res = nm_sel<T>(big, nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(T(0))), nm_sub<T>(nm_dup<T>(pi), two_p), two_p), nm_sub<T>(nm_dup<T>(pio2), nm_or_sign<T>(p, vx)));
    if constexpr (Fast) return as<V>(res);
    res = nm_sel<T>(nm_cgt<T>(a, one), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V sinh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), half = nm_dup<T>(T(0.5)), a = nm_abs<T>(vx), a2 = nm_mul<T>(a, a), a3 = nm_mul<T>(a2, a);
    constexpr T half_ovf = sizeof(T) == 4 ? T(88.0f) : T(709.0);
    nm_vec_t<T> sm;
    if constexpr (sizeof(T) == 4) sm = nm_fma<T>(nm_horner<T>(a2, 0x1.555556p-3f, 0x1.111112p-7f, 0x1.a01a02p-13f, 0x1.71de3ap-19f, 0x1.ae6456p-26f), a3, a);
    else sm = nm_fma<T>(nm_horner<T>(a2, 0x1.5555555555555p-3, 0x1.1111111111111p-7, 0x1.a01a01a01a01ap-13,
        0x1.71de3a556c734p-19, 0x1.ae64567f544e4p-26, 0x1.6124613a86d09p-33,
        0x1.ae7f3e733b81fp-41, 0x1.952c77030ad4ap-49, 0x1.2f49b46814157p-57, 0x1.71b8ef6dcf572p-66), a3, a);
    const auto e = as<nm_vec_t<T>>(exp_<ISA, T, Fast>(armneon_tag{}, as<V>(a)));
    auto res = nm_sel<T>(nm_cle<T>(a, nm_dup<T>(T(1))), sm, nm_mul<T>(half, nm_sub<T>(e, nm_div<T>(nm_dup<T>(T(1)), e))));
    if constexpr (Fast) return as<V>(nm_or_sign<T>(res, vx));
    const auto h = as<nm_vec_t<T>>(exp_<ISA, T, false>(armneon_tag{}, as<V>(nm_mul<T>(a, half))));
    res = nm_or_sign<T>(nm_sel<T>(nm_cgt<T>(a, nm_dup<T>(half_ovf)), nm_mul<T>(nm_mul<T>(half, h), h), res), vx);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V cosh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), half = nm_dup<T>(T(0.5)), a = nm_abs<T>(vx);
    constexpr T half_ovf = sizeof(T) == 4 ? T(88.0f) : T(709.0);
    const auto e = as<nm_vec_t<T>>(exp_<ISA, T, Fast>(armneon_tag{}, as<V>(a)));
    const auto med = nm_mul<T>(half, nm_add<T>(e, nm_div<T>(nm_dup<T>(T(1)), e)));
    if constexpr (Fast) return as<V>(med);
    const auto h = as<nm_vec_t<T>>(exp_<ISA, T, false>(armneon_tag{}, as<V>(nm_mul<T>(a, half))));
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_sel<T>(nm_cgt<T>(a, nm_dup<T>(half_ovf)), nm_mul<T>(nm_mul<T>(half, h), h), med)));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V tanh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), two = nm_dup<T>(T(2)), a = nm_abs<T>(vx);
    constexpr T sat_lim = sizeof(T) == 4 ? T(9.1f) : T(19.1);
    const auto t = as<nm_vec_t<T>>(expm1_<ISA, T, Fast>(armneon_tag{}, as<V>(nm_mul<T>(two, a))));
    auto res = nm_sel<T>(nm_cgt<T>(a, nm_dup<T>(sat_lim)), nm_dup<T>(T(1)), nm_div<T>(t, nm_add<T>(t, two)));
    if constexpr (Fast) return as<V>(nm_or_sign<T>(res, vx));
    res = nm_sel<T>(nm_ceq<T>(a, nm_dup<T>(T(0))), a, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_or_sign<T>(res, vx)));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V cbrt_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), a0 = nm_abs<T>(vx);
    constexpr T sub_scale = sizeof(T) == 4 ? T(16777216.0f) : T(18014398509481984.0);
    constexpr T sub_inv = sizeof(T) == 4 ? T(0.00390625f) : T(0.000003814697265625);
    constexpr T min_norm = sizeof(T) == 4 ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1p120f) : T(0x1p1016);
    constexpr T big_scale = sizeof(T) == 4 ? T(0x1p-24f) : T(0x1p-54);
    constexpr T big_inv = sizeof(T) == 4 ? T(256.0f) : T(262144.0);
    auto a = a0;
    if constexpr (!Fast) {
        a = nm_sel<T>(nm_clt<T>(a0, nm_dup<T>(min_norm)), nm_mul<T>(a0, nm_dup<T>(sub_scale)), a0);
        a = nm_sel<T>(nm_cgt<T>(a0, nm_dup<T>(big_lim)), nm_mul<T>(a0, nm_dup<T>(big_scale)), a);
    }
    nm_vec_t<T> y;
    if constexpr (sizeof(T) == 4) y = vreinterpretq_f32_s32(vaddq_s32(vcvtnq_s32_f32(vmulq_f32(vcvtq_f32_s32(vreinterpretq_s32_f32(a)), vdupq_n_f32(1.0f / 3.0f))), vdupq_n_s32(0x2a517d47)));
    else { alignas(16) u64 bi[2]; vst1q_u64(bi, vreinterpretq_u64_f64(a)); bi[0] = 0x2a9f7893e6b00000ull + bi[0] / 3ull; bi[1] = 0x2a9f7893e6b00000ull + bi[1] / 3ull; y = vreinterpretq_f64_u64(vld1q_u64(bi)); }
    const auto two = nm_dup<T>(T(2));
    auto halley = [&](nm_vec_t<T> yn) raze_always_inline_lambda { const auto y3 = nm_mul<T>(nm_mul<T>(yn, yn), yn); return nm_mul<T>(yn, nm_div<T>(nm_fma<T>(two, a, y3), nm_fma<T>(two, y3, a))); };
    y = halley(y); y = halley(y); if constexpr (sizeof(T) == 8) y = halley(y);
    if constexpr (Fast) return as<V>(nm_or_sign<T>(y, vx));
    auto res = nm_sel<T>(nm_clt<T>(a0, nm_dup<T>(min_norm)), nm_mul<T>(y, nm_dup<T>(sub_inv)), y);
    res = nm_sel<T>(nm_cgt<T>(a0, nm_dup<T>(big_lim)), nm_mul<T>(y, nm_dup<T>(big_inv)), res);
    res = nm_sel<T>(nm_mor<T>(nm_ceq<T>(a0, nm_dup<T>(T(0))), nm_is_nf<T>(a0)), a0, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_or_sign<T>(res, vx)));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V hypot_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0)), inf = nm_dup<T>(std::numeric_limits<T>::infinity());
    const auto a = nm_abs<T>(vx), b = nm_abs<T>(vy), m = nm_max<T>(a, b), n = nm_min<T>(a, b);
    const auto m_safe = nm_sel<T>(nm_mor<T>(nm_ceq<T>(m, zero), nm_is_nf<T>(m)), nm_dup<T>(T(1)), m);
    nm_ivec_t<T> e; (void)nm_norm_pos<T>(m_safe, e);
    const auto neg_e = nm_isub<T>(nm_dupi<T>(0), e);
    const auto ms = nm_ldexp<T>(m_safe, neg_e), ns = nm_ldexp<T>(n, neg_e);
    auto res = nm_ldexp<T>(nm_sqrt<T>(nm_fma<T>(ms, ms, nm_mul<T>(ns, ns))), e);
    res = nm_sel<T>(nm_ceq<T>(m, zero), zero, res);
    res = nm_sel<T>(nm_mor<T>(nm_is_nan<T>(a), nm_is_nan<T>(b)), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_mor<T>(nm_is_inf<T>(a), nm_is_inf<T>(b)), inf, res));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V hypot_(armneon_tag, V x, V y, V z) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), vz = as<nm_vec_t<T>>(z), zero = nm_dup<T>(T(0)), inf = nm_dup<T>(std::numeric_limits<T>::infinity());
    const auto a = nm_abs<T>(vx), b = nm_abs<T>(vy), c = nm_abs<T>(vz), m = nm_max<T>(nm_max<T>(a, b), c);
    const auto m_safe = nm_sel<T>(nm_mor<T>(nm_ceq<T>(m, zero), nm_is_nf<T>(m)), nm_dup<T>(T(1)), m);
    nm_ivec_t<T> e; (void)nm_norm_pos<T>(m_safe, e);
    const auto neg_e = nm_isub<T>(nm_dupi<T>(0), e);
    const auto as_ = nm_ldexp<T>(a, neg_e), bs_ = nm_ldexp<T>(b, neg_e), cs_ = nm_ldexp<T>(c, neg_e);
    auto res = nm_ldexp<T>(nm_sqrt<T>(nm_fma<T>(as_, as_, nm_fma<T>(bs_, bs_, nm_mul<T>(cs_, cs_)))), e);
    res = nm_sel<T>(nm_ceq<T>(m, zero), zero, res);
    res = nm_sel<T>(nm_mor<T>(nm_mor<T>(nm_is_nan<T>(a), nm_is_nan<T>(b)), nm_is_nan<T>(c)), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_mor<T>(nm_mor<T>(nm_is_inf<T>(a), nm_is_inf<T>(b)), nm_is_inf<T>(c)), inf, res));
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V pow_(armneon_tag, V x, V y) noexcept {
    if constexpr (Fast) return exp2_<ISA, T, true>(armneon_tag{}, as<V>(nm_mul<T>(as<nm_vec_t<T>>(y), as<nm_vec_t<T>>(log2_<ISA, T, true>(armneon_tag{}, x)))));
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0));
    const auto bad_x = nm_mor<T>(nm_mor<T>(nm_cle<T>(vx, zero), nm_ceq<T>(vx, nm_dup<T>(T(1)))), nm_is_nf<T>(vx));
    const auto bad_y = nm_mor<T>(nm_ceq<T>(vy, zero), nm_is_nf<T>(vy));
    const auto xs = nm_sel<T>(bad_x, nm_dup<T>(T(1)), vx), ys = nm_sel<T>(bad_y, nm_dup<T>(T(1)), vy);
    nm_vec_t<T> ef, lm; nm_log_core<T>(xs, ef, lm);
    constexpr T l2e_hi = sizeof(T) == 4 ? T(0x1.714000p+0f) : T(0x1.71547652b8000p+0);
    constexpr T l2e_lo = sizeof(T) == 4 ? T(0x1.47652cp-12f) : T(0x1.7f0bbbe87fed0p-43);
    const auto lm_hi = nm_mul<T>(lm, nm_dup<T>(l2e_hi)), lm_lo = nm_mul<T>(lm, nm_dup<T>(l2e_lo));
    const auto l_hi = nm_add<T>(ef, lm_hi), l_lo = nm_add<T>(nm_sub<T>(lm_hi, nm_sub<T>(l_hi, ef)), lm_lo);
    const auto p_hi = nm_mul<T>(ys, l_hi), p_lo = nm_fma<T>(ys, l_lo, nm_fms<T>(ys, l_hi, p_hi));
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T ovf = sizeof(T) == 4 ? T(128.0f) : T(1024.0), udf = sizeof(T) == 4 ? T(-150.0f) : T(-1075.0);
    const auto pc = nm_min<T>(nm_max<T>(p_hi, nm_dup<T>(udf)), nm_dup<T>(ovf)), kf = nm_rint<T>(pc);
    const auto r = nm_mul<T>(nm_add<T>(nm_sub<T>(pc, kf), p_lo), nm_dup<T>(ln2));
    auto res = nm_ldexp<T>(nm_add<T>(nm_dup<T>(T(1)), nm_add<T>(r, nm_exp_tail<T>(r))), nm_cvt_to_i<T>(kf));
    res = nm_sel<T>(nm_cge<T>(p_hi, nm_dup<T>(ovf)), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_cle<T>(p_hi, nm_dup<T>(udf)), zero, res);
    return as<V>(nm_slow_bin<T>(vx, vy, res, nm_mor<T>(bad_x, bad_y), [](T a, T b){ return std::pow(a, b); }));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V asinh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), a = nm_abs<T>(vx), a2 = nm_mul<T>(a, a);
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1.0p12f) : T(0x1.0p27), small_lim = sizeof(T) == 4 ? T(0x1.0p-12f) : T(0x1.0p-27);
    auto res = as<nm_vec_t<T>>(log1p_<ISA, T>(armneon_tag{}, as<V>(nm_add<T>(a, nm_div<T>(a2, nm_add<T>(one, nm_sqrt<T>(nm_add<T>(one, a2))))))));
    res = nm_sel<T>(nm_cge<T>(a, nm_dup<T>(big_lim)), nm_add<T>(as<nm_vec_t<T>>(log_<ISA, T>(armneon_tag{}, as<V>(a))), nm_dup<T>(ln2)), res);
    res = nm_sel<T>(nm_clt<T>(a, nm_dup<T>(small_lim)), a, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_or_sign<T>(res, vx)));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V acosh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), two = nm_dup<T>(T(2));
    constexpr T ln2 = sizeof(T) == 4 ? T(0x1.62e430p-1f) : T(0x1.62e42fefa39efp-1);
    constexpr T big_lim = sizeof(T) == 4 ? T(0x1.0p12f) : T(0x1.0p27);
    const auto xs = nm_max<T>(vx, one), ts = nm_max<T>(nm_sub<T>(vx, one), nm_dup<T>(T(0)));
    auto res = as<nm_vec_t<T>>(log1p_<ISA, T>(armneon_tag{}, as<V>(nm_add<T>(ts, nm_sqrt<T>(nm_fma<T>(ts, ts, nm_mul<T>(two, ts)))))));
    res = nm_sel<T>(nm_cge<T>(xs, nm_dup<T>(big_lim)), nm_add<T>(as<nm_vec_t<T>>(log_<ISA, T>(armneon_tag{}, as<V>(xs))), nm_dup<T>(ln2)), res);
    res = nm_sel<T>(nm_clt<T>(vx, one), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V atanh_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), half = nm_dup<T>(T(0.5)), two = nm_dup<T>(T(2)), a = nm_abs<T>(vx);
    const auto u = nm_sel<T>(nm_clt<T>(a, one), nm_div<T>(nm_mul<T>(two, a), nm_sub<T>(one, a)), nm_dup<T>(T(0)));
    auto res = nm_mul<T>(half, as<nm_vec_t<T>>(log1p_<ISA, T>(armneon_tag{}, as<V>(u))));
    res = nm_sel<T>(nm_ceq<T>(a, one), nm_dup<T>(std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_cgt<T>(a, one), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    res = nm_sel<T>(nm_ceq<T>(a, nm_dup<T>(T(0))), a, res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, nm_or_sign<T>(res, vx)));
}

// --- Native Cody erf/erfc, high-accuracy lgamma/tgamma, fmod/remainder, lerp, midpoint, sign ---
template <arch::ISA ISA, std::floating_point T, bool Fast = false>
raze_always_inline nm_vec_t<T> nm_exp_neg_sq(nm_vec_t<T> ax) noexcept {
    const auto xsq = nm_mul<T>(nm_trunc<T>(nm_mul<T>(ax, nm_dup<T>(T(16.0)))), nm_dup<T>(T(0.0625)));
    const auto del = nm_mul<T>(nm_sub<T>(ax, xsq), nm_add<T>(ax, xsq));
    const auto e1 = as<nm_vec_t<T>>(exp_<ISA, T, Fast>(armneon_tag{}, nm_neg<T>(nm_mul<T>(xsq, xsq))));
    const auto e2 = as<nm_vec_t<T>>(exp_<ISA, T, Fast>(armneon_tag{}, nm_neg<T>(del)));
    return nm_mul<T>(e1, e2);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false>
raze_always_inline nm_vec_t<T> nm_cody_erf(nm_vec_t<T> x, bool want_erfc) noexcept {
    const auto one = nm_dup<T>(T(1)), two = nm_dup<T>(T(2)), zero = nm_dup<T>(T(0)), ax = nm_abs<T>(x);
    const auto y1 = nm_mul<T>(ax, ax);
    auto n1 = nm_fma<T>(nm_dup<T>(T(1.85777706184603153e-1)), y1, nm_dup<T>(T(3.16112374387056560e00)));
    n1 = nm_fma<T>(n1, y1, nm_dup<T>(T(1.13864154151050156e02)));
    n1 = nm_fma<T>(n1, y1, nm_dup<T>(T(3.77485237685302021e02)));
    n1 = nm_fma<T>(n1, y1, nm_dup<T>(T(3.20937758913846947e03)));
    auto d1 = nm_add<T>(y1, nm_dup<T>(T(2.36012909523441209e01)));
    d1 = nm_fma<T>(d1, y1, nm_dup<T>(T(2.44024637934444173e02)));
    d1 = nm_fma<T>(d1, y1, nm_dup<T>(T(1.28261652607737228e03)));
    d1 = nm_fma<T>(d1, y1, nm_dup<T>(T(2.84423683343917062e03)));
    const auto r1_raw = nm_div<T>(nm_mul<T>(x, n1), d1);
    auto n2 = nm_fma<T>(nm_dup<T>(T(2.15311535474403846e-8)), ax, nm_dup<T>(T(5.64188496988670089e-1)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(8.88314979438837594e00)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(6.61191906371416295e01)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(2.98635138197400131e02)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(8.81952221241769090e02)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(1.71204761263407058e03)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(2.05107837782607147e03)));
    n2 = nm_fma<T>(n2, ax, nm_dup<T>(T(1.23033935479799725e03)));
    auto d2 = nm_add<T>(ax, nm_dup<T>(T(1.57449261107098347e01)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(1.17693950891312499e02)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(5.37181101862009858e02)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(1.62138957456669019e03)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(3.29079923573345963e03)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(4.36261909014324716e03)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(3.43936767414372164e03)));
    d2 = nm_fma<T>(d2, ax, nm_dup<T>(T(1.23033935480374942e03)));
    const auto ax_safe = nm_max<T>(ax, nm_dup<T>(T(4.0)));
    const auto y3 = nm_div<T>(one, nm_mul<T>(ax_safe, ax_safe));
    auto n3 = nm_fma<T>(nm_dup<T>(T(1.63153871373020978e-2)), y3, nm_dup<T>(T(3.05326634961232344e-1)));
    n3 = nm_fma<T>(n3, y3, nm_dup<T>(T(3.60344899949804439e-1)));
    n3 = nm_fma<T>(n3, y3, nm_dup<T>(T(1.25781726111229246e-1)));
    n3 = nm_fma<T>(n3, y3, nm_dup<T>(T(1.60837851487422766e-2)));
    n3 = nm_fma<T>(n3, y3, nm_dup<T>(T(6.58749161529837803e-4)));
    auto d3 = nm_add<T>(y3, nm_dup<T>(T(2.56852019228982242e00)));
    d3 = nm_fma<T>(d3, y3, nm_dup<T>(T(1.87295284992346047e00)));
    d3 = nm_fma<T>(d3, y3, nm_dup<T>(T(5.27905102951428412e-1)));
    d3 = nm_fma<T>(d3, y3, nm_dup<T>(T(6.05183413124413191e-2)));
    d3 = nm_fma<T>(d3, y3, nm_dup<T>(T(2.33520497626869185e-3)));
    constexpr T inv_sqrtpi = sizeof(T) == 4 ? T(0x1.20dd76p-1f) : T(0x1.20dd750429b6dp-1);
    const auto r3_coef = nm_div<T>(nm_sub<T>(nm_dup<T>(inv_sqrtpi), nm_div<T>(nm_mul<T>(y3, n3), d3)), ax_safe);
    const auto coef = nm_sel<T>(nm_cgt<T>(ax, nm_dup<T>(T(4.0))), r3_coef, nm_div<T>(n2, d2));
    const auto tail = nm_mul<T>(nm_exp_neg_sq<ISA, T, Fast>(Fast ? ax : nm_min<T>(ax, nm_dup<T>(sizeof(T) == 4 ? T(12.0f) : T(28.0)))), coef);
    const auto m_r1 = nm_cle<T>(ax, nm_dup<T>(T(0.46875)));
    if (!want_erfc) {
        auto res = nm_sel<T>(m_r1, r1_raw, nm_or_sign<T>(nm_sub<T>(one, tail), x));
        if constexpr (Fast) return res;
        res = nm_sel<T>(nm_cgt<T>(ax, nm_dup<T>(sizeof(T) == 4 ? T(4.0f) : T(6.0))), nm_or_sign<T>(one, x), res);
        res = nm_sel<T>(nm_ceq<T>(x, zero), x, res);
        return nm_sel<T>(nm_is_nan<T>(x), x, res);
    }
    auto res = nm_sel<T>(m_r1, nm_sub<T>(one, r1_raw), nm_sel<T>(nm_clt<T>(x, zero), nm_sub<T>(two, tail), tail));
    if constexpr (Fast) return res;
    constexpr T udf = sizeof(T) == 4 ? T(10.1f) : T(27.3);
    res = nm_sel<T>(nm_cgt<T>(x, nm_dup<T>(udf)), zero, res);
    res = nm_sel<T>(nm_clt<T>(x, nm_dup<T>(-udf)), two, res);
    return nm_sel<T>(nm_is_nan<T>(x), x, res);
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V erf_(armneon_tag, V x) noexcept { return as<V>(nm_cody_erf<ISA, T, Fast>(as<nm_vec_t<T>>(x), false)); }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V>
raze_nodiscard raze_always_inline V erfc_(armneon_tag, V x) noexcept { return as<V>(nm_cody_erf<ISA, T, Fast>(as<nm_vec_t<T>>(x), true)); }

template <std::floating_point T> raze_always_inline nm_vec_t<T> nm_stirling_poly(nm_vec_t<T> x) noexcept {
    const auto r = nm_div<T>(nm_dup<T>(T(1)), x), r2 = nm_mul<T>(r, r);
    if constexpr (sizeof(T) == 4) return nm_mul<T>(r, nm_horner<T>(r2, 0x1.555556p-4f, -0x1.6c16c2p-9f, 0x1.a01a02p-11f, -0x1.381382p-11f));
    else return nm_mul<T>(r, nm_horner<T>(r2, 0x1.5555555555555p-4, -0x1.6c16c16c16c17p-9, 0x1.a01a01a01a01ap-11,
        -0x1.3813813813814p-11, 0x1.b951e2b18ff23p-11, -0x1.f6ab0d9993c7dp-10, 0x1.a41a41a41a41ap-8, -0x1.e4286cb0f5398p-6));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V lgamma_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), two = nm_dup<T>(T(2)), three = nm_dup<T>(T(3)), ten = nm_dup<T>(T(10));
    constexpr T hi_fast = sizeof(T) == 4 ? T(1.0e35f) : T(1.0e300);
    constexpr T log_sqrt_2pi = sizeof(T) == 4 ? T(0x1.d67f1cp-1f) : T(0x1.d67f1c864beb4p-1);
    const auto slow = nm_mor<T>(nm_mor<T>(nm_clt<T>(vx, two), nm_cgt<T>(vx, nm_dup<T>(hi_fast))), nm_is_nf<T>(vx));
    const auto is_small = nm_clt<T>(vx, ten);
    auto z = nm_sel<T>(nm_mor<T>(slow, nm_cge<T>(vx, ten)), two, vx), p = one;
    for (int i = 0; i < 8; ++i) { const auto g = nm_cge<T>(z, three), zm1 = nm_sub<T>(z, one); p = nm_sel<T>(g, nm_mul<T>(p, zm1), p); z = nm_sel<T>(g, zm1, z); }
    const auto t = nm_sub<T>(z, two), u = nm_fms<T>(two, t, one);
    nm_vec_t<T> lp;
    if constexpr (sizeof(T) == 4) lp = nm_mul<T>(t, nm_horner<T>(u, 5.69365742e-01f, 1.33790899e-01f, -1.12014996e-02f, 1.35963211e-03f, -1.93255506e-04f, 2.99998924e-05f, -5.22800741e-06f, 8.91020218e-07f));
    else lp = nm_mul<T>(t, nm_horner<T>(u, 0x1.2383e809a67e8p-1, 0x1.1200f695b0dd9p-3, -0x1.6f0ca9a1c293cp-7, 0x1.646ae6e418dd2p-10,
        -0x1.95b1157332d09p-13, 0x1.f7e4616017dc7p-16, -0x1.4a5d13770188ep-18, 0x1.c135f8ee8a0cdp-21,
        -0x1.39576f7996e16p-23, 0x1.bd75b0c00118dp-26, -0x1.414adfb25b4a6p-28, 0x1.d48f29c20b2d4p-31,
        -0x1.5591e2dddbae4p-33, 0x1.fa287f25c289bp-36, -0x1.b7616e90ce003p-38, 0x1.499f096ed5992p-40));
    const auto lg_sm = nm_add<T>(lp, as<nm_vec_t<T>>(log_<ISA, T>(armneon_tag{}, as<V>(p))));
    const auto y = nm_sel<T>(nm_mor<T>(slow, is_small), ten, vx);
    const auto lg_bg = nm_fma<T>(nm_sub<T>(y, nm_dup<T>(T(0.5))), as<nm_vec_t<T>>(log_<ISA, T>(armneon_tag{}, as<V>(y))), nm_add<T>(nm_sub<T>(nm_dup<T>(log_sqrt_2pi), y), nm_stirling_poly<T>(y)));
    return as<V>(nm_slow<T>(vx, nm_sel<T>(is_small, lg_sm, lg_bg), slow, [](T v){ return std::lgamma(v); }));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V tgamma_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), two = nm_dup<T>(T(2)), three = nm_dup<T>(T(3)), ten = nm_dup<T>(T(10));
    constexpr T hi_fast = sizeof(T) == 4 ? T(34.9f) : T(170.5);
    constexpr T sqrt_2pi = sizeof(T) == 4 ? T(0x1.40d932p+1f) : T(0x1.40d931ff62705p+1);
    constexpr T log2e = sizeof(T) == 4 ? T(0x1.715476p+0f) : T(0x1.71547652b82fep+0);
    constexpr T ln2_hi = sizeof(T) == 4 ? T(0x1.62e400p-1f) : T(0x1.62e42fefa0000p-1);
    constexpr T ln2_lo = sizeof(T) == 4 ? T(0x1.7f7d1cp-20f) : T(0x1.cf79abc9e3b3ap-40);
    const auto slow = nm_mor<T>(nm_mor<T>(nm_clt<T>(vx, nm_dup<T>(T(0.5))), nm_cgt<T>(vx, nm_dup<T>(hi_fast))), nm_is_nf<T>(vx));
    const auto is_small = nm_clt<T>(vx, ten);
    auto z = nm_sel<T>(nm_mor<T>(slow, nm_cge<T>(vx, ten)), two, vx), mp = one, dp = one;
    for (int i = 0; i < 2; ++i) { const auto l = nm_clt<T>(z, two); dp = nm_sel<T>(l, nm_mul<T>(dp, z), dp); z = nm_sel<T>(l, nm_add<T>(z, one), z); }
    for (int i = 0; i < 8; ++i) { const auto g = nm_cge<T>(z, three), zm1 = nm_sub<T>(z, one); mp = nm_sel<T>(g, nm_mul<T>(mp, zm1), mp); z = nm_sel<T>(g, zm1, z); }
    const auto t = nm_sub<T>(z, two), u = nm_fms<T>(two, t, one);
    nm_vec_t<T> gz;
    if constexpr (sizeof(T) == 4) gz = nm_fma<T>(t, nm_horner<T>(u, 6.58680778e-01f, 2.76053744e-01f, 5.12255046e-02f, 1.22423044e-02f, 1.46707810e-03f, 3.05481497e-04f, 1.88086629e-05f, 6.30125762e-06f), one);
    else gz = nm_fma<T>(t, nm_horner<T>(u, 0x1.513e9b51ece40p-1, 0x1.1aadd53f744a6p-2, 0x1.a3a3c0604d849p-5, 0x1.9127965143bcfp-7,
        0x1.8089121b076bap-10, 0x1.4082a8ba7ca31p-12, 0x1.407239f102985p-16, 0x1.93b25ced5c6f3p-18,
        -0x1.044fa374b5c9fp-23, 0x1.256248d812408p-23, -0x1.2155c6920286bp-26, 0x1.29c789aeb42b3p-28,
        -0x1.acce885462fbbp-31, 0x1.65b4dbd1b92c3p-33, -0x1.509e372a3c6dep-35, 0x1.0ecea0cccec55p-37), one);
    const auto tg_sm = nm_div<T>(nm_mul<T>(gz, mp), dp);
    const auto y = nm_sel<T>(nm_mor<T>(slow, is_small), ten, vx);
    nm_vec_t<T> ln_hi, ln_lo; nm_log_hilo<T>(y, ln_hi, ln_lo);
    const auto ym = nm_sub<T>(y, nm_dup<T>(T(0.5))), p_hi = nm_mul<T>(ym, ln_hi);
    const auto p_lo = nm_fma<T>(ym, ln_lo, nm_fms<T>(ym, ln_hi, p_hi));
    const auto ny = nm_neg<T>(y), s = nm_add<T>(p_hi, ny), v = nm_sub<T>(s, p_hi);
    const auto e_s = nm_add<T>(nm_sub<T>(p_hi, nm_sub<T>(s, v)), nm_sub<T>(ny, v));
    const auto ltail = nm_add<T>(nm_add<T>(p_lo, e_s), nm_stirling_poly<T>(y));
    const auto kf = nm_rint<T>(nm_mul<T>(s, nm_dup<T>(log2e)));
    auto r = nm_fnma<T>(kf, nm_dup<T>(ln2_hi), s); r = nm_add<T>(nm_fnma<T>(kf, nm_dup<T>(ln2_lo), r), ltail);
    const auto tg_bg = nm_ldexp<T>(nm_mul<T>(nm_dup<T>(sqrt_2pi), nm_add<T>(one, nm_add<T>(r, nm_exp_tail<T>(r)))), nm_cvt_to_i<T>(kf));
    return as<V>(nm_slow<T>(vx, nm_sel<T>(is_small, tg_sm, tg_bg), slow, [](T v){ return std::tgamma(v); }));
}

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fmod_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0));
    constexpr T max_q = sizeof(T) == 4 ? T(0x1.0p23f) : T(0x1.0p52), min_norm = sizeof(T) == 4 ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    const auto bad = nm_mor<T>(nm_mor<T>(nm_is_nf<T>(vx), nm_is_nf<T>(vy)), nm_mor<T>(nm_clt<T>(nm_abs<T>(vx), nm_dup<T>(min_norm)), nm_clt<T>(nm_abs<T>(vy), nm_dup<T>(min_norm))));
    const auto ys = nm_sel<T>(bad, nm_dup<T>(T(1)), vy), q = nm_trunc<T>(nm_div<T>(vx, ys)), p = nm_mul<T>(q, ys);
    auto r = nm_sub<T>(nm_sub<T>(vx, p), nm_fms<T>(q, ys, p));
    r = nm_sel<T>(nm_ceq<T>(r, zero), nm_or_sign<T>(zero, vx), r);
    return as<V>(nm_slow_bin<T>(vx, vy, r, nm_mor<T>(bad, nm_cge<T>(nm_abs<T>(q), nm_dup<T>(max_q))), [](T a, T b){ return std::fmod(a, b); }));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V remainder_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0));
    constexpr T max_q = sizeof(T) == 4 ? T(0x1.0p23f) : T(0x1.0p52), min_norm = sizeof(T) == 4 ? T(1.17549435e-38f) : T(2.2250738585072014e-308);
    const auto bad = nm_mor<T>(nm_mor<T>(nm_is_nf<T>(vx), nm_is_nf<T>(vy)), nm_mor<T>(nm_clt<T>(nm_abs<T>(vx), nm_dup<T>(min_norm)), nm_clt<T>(nm_abs<T>(vy), nm_dup<T>(min_norm))));
    const auto ys = nm_sel<T>(bad, nm_dup<T>(T(1)), vy), q = nm_rint<T>(nm_div<T>(vx, ys)), p = nm_mul<T>(q, ys);
    auto r = nm_sub<T>(nm_sub<T>(vx, p), nm_fms<T>(q, ys, p));
    r = nm_sel<T>(nm_ceq<T>(r, zero), nm_or_sign<T>(zero, vx), r);
    return as<V>(nm_slow_bin<T>(vx, vy, r, nm_mor<T>(bad, nm_cge<T>(nm_abs<T>(q), nm_dup<T>(max_q))), [](T a, T b){ return std::remainder(a, b); }));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fdim_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y);
    return as<V>(nm_sel<T>(nm_mor<T>(nm_is_nan<T>(vx), nm_is_nan<T>(vy)), nm_add<T>(vx, vy), nm_max<T>(nm_sub<T>(vx, vy), nm_dup<T>(T(0)))));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V lerp_(armneon_tag, V a, V b, V t) noexcept {
    const auto va = as<nm_vec_t<T>>(a), vb = as<nm_vec_t<T>>(b), vt = as<nm_vec_t<T>>(t), zero = nm_dup<T>(T(0)), one = nm_dup<T>(T(1));
    const auto exact = nm_mor<T>(nm_mand<T>(nm_cle<T>(va, zero), nm_cge<T>(vb, zero)), nm_mand<T>(nm_cge<T>(va, zero), nm_cle<T>(vb, zero)));
    auto r = nm_sel<T>(nm_mor<T>(exact, nm_ceq<T>(vt, one)), nm_fma<T>(vt, vb, nm_fnma<T>(vt, va, va)), nm_fma<T>(vt, nm_sub<T>(vb, va), va));
    r = nm_sel<T>(nm_ceq<T>(vt, one), vb, r); r = nm_sel<T>(nm_ceq<T>(va, vb), va, r);
    r = nm_sel<T>(nm_mor<T>(nm_mor<T>(nm_is_nan<T>(va), nm_is_nan<T>(vb)), nm_is_nan<T>(vt)), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), r);
    const auto slow = nm_mor<T>(nm_mor<T>(nm_is_nf<T>(va), nm_is_nf<T>(vb)), nm_is_nf<T>(vt));
    if (nm_any<T>(slow)) [[unlikely]] {
        constexpr sizetype N = 16 / sizeof(T);
        alignas(16) T ba[N], bb[N], bt[N], br[N];
        alignas(16) std::conditional_t<sizeof(T) == 4, u32, u64> bm[N];
        if constexpr (sizeof(T) == 4) { vst1q_f32(ba, va); vst1q_f32(bb, vb); vst1q_f32(bt, vt); vst1q_f32(br, r); vst1q_u32(bm, slow); }
        else { vst1q_f64(ba, va); vst1q_f64(bb, vb); vst1q_f64(bt, vt); vst1q_f64(br, r); vst1q_u64(bm, slow); }
        for (sizetype i = 0; i < N; ++i) if (bm[i]) br[i] = std::lerp(ba[i], bb[i], bt[i]);
        if constexpr (sizeof(T) == 4) return as<V>(vld1q_f32(br)); else return as<V>(vld1q_f64(br));
    }
    return as<V>(r);
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V midpoint_(armneon_tag, V a, V b) noexcept {
    if constexpr (std::floating_point<T>) {
        constexpr T lo = std::numeric_limits<T>::min() * T(2), hi = std::numeric_limits<T>::max() / T(2);
        const auto va = as<nm_vec_t<T>>(a), vb = as<nm_vec_t<T>>(b), half = nm_dup<T>(T(0.5)), aa = nm_abs<T>(va), ab = nm_abs<T>(vb);
        const auto rs = nm_mul<T>(nm_add<T>(va, vb), half), rh = nm_fma<T>(half, vb, nm_mul<T>(half, va));
        const auto at = nm_clt<T>(aa, nm_dup<T>(lo)), bt = nm_clt<T>(ab, nm_dup<T>(lo));
        auto r = nm_sel<T>(nm_mand<T>(nm_cle<T>(aa, nm_dup<T>(hi)), nm_cle<T>(ab, nm_dup<T>(hi))), rs, rh);
        r = nm_sel<T>(at, nm_fma<T>(half, vb, va), r); r = nm_sel<T>(bt, nm_fma<T>(half, va, vb), r);
        return as<V>(nm_sel<T>(nm_ceq<T>(va, vb), va, nm_sel<T>(nm_mand<T>(at, bt), rs, r)));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) { const auto va = neon_s8(a), vb = neon_s8(b), xr = veorq_s8(va, vb); return as<V>(vaddq_s8(vaddq_s8(vandq_s8(va, vb), vshrq_n_s8(xr, 1)), vandq_s8(vandq_s8(xr, vdupq_n_s8(1)), vreinterpretq_s8_u8(vcgtq_s8(va, vb))))); }
    else if constexpr (sizeof(T) == 1) { const auto va = neon_u8(a), vb = neon_u8(b), xr = veorq_u8(va, vb); return as<V>(vaddq_u8(vaddq_u8(vandq_u8(va, vb), vshrq_n_u8(xr, 1)), vandq_u8(vandq_u8(xr, vdupq_n_u8(1)), vcgtq_u8(va, vb)))); }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) { const auto va = neon_s16(a), vb = neon_s16(b), xr = veorq_s16(va, vb); return as<V>(vaddq_s16(vaddq_s16(vandq_s16(va, vb), vshrq_n_s16(xr, 1)), vandq_s16(vandq_s16(xr, vdupq_n_s16(1)), vreinterpretq_s16_u16(vcgtq_s16(va, vb))))); }
    else if constexpr (sizeof(T) == 2) { const auto va = neon_u16(a), vb = neon_u16(b), xr = veorq_u16(va, vb); return as<V>(vaddq_u16(vaddq_u16(vandq_u16(va, vb), vshrq_n_u16(xr, 1)), vandq_u16(vandq_u16(xr, vdupq_n_u16(1)), vcgtq_u16(va, vb)))); }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) { const auto va = neon_s32(a), vb = neon_s32(b), xr = veorq_s32(va, vb); return as<V>(vaddq_s32(vaddq_s32(vandq_s32(va, vb), vshrq_n_s32(xr, 1)), vandq_s32(vandq_s32(xr, vdupq_n_s32(1)), vreinterpretq_s32_u32(vcgtq_s32(va, vb))))); }
    else if constexpr (sizeof(T) == 4) { const auto va = neon_u32(a), vb = neon_u32(b), xr = veorq_u32(va, vb); return as<V>(vaddq_u32(vaddq_u32(vandq_u32(va, vb), vshrq_n_u32(xr, 1)), vandq_u32(vandq_u32(xr, vdupq_n_u32(1)), vcgtq_u32(va, vb)))); }
    else if constexpr (std::is_signed_v<T>) { const auto va = neon_s64(a), vb = neon_s64(b), xr = veorq_s64(va, vb); return as<V>(vaddq_s64(vaddq_s64(vandq_s64(va, vb), vshrq_n_s64(xr, 1)), vandq_s64(vandq_s64(xr, vdupq_n_s64(1)), vreinterpretq_s64_u64(vcgtq_s64(va, vb))))); }
    else { const auto va = neon_u64(a), vb = neon_u64(b), xr = veorq_u64(va, vb); return as<V>(vaddq_u64(vaddq_u64(vandq_u64(va, vb), vshrq_n_u64(xr, 1)), vandq_u64(vandq_u64(xr, vdupq_n_u64(1)), vcgtq_u64(va, vb)))); }
}
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline V sign_(armneon_tag, V x) noexcept {
    if constexpr (std::floating_point<T>) {
        const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), one = nm_dup<T>(T(1));
        auto r = nm_sel<T>(nm_cgt<T>(vx, zero), one, nm_neg<T>(one));
        r = nm_sel<T>(nm_ceq<T>(vx, zero), vx, r);
        return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, r));
    }
    else if constexpr (sizeof(T) == 1 && std::is_signed_v<T>) { const auto vx = neon_s8(x), z = vdupq_n_s8(0); return as<V>(vbslq_s8(vcltq_s8(vx, z), vdupq_n_s8(-1), vbslq_s8(vcgtq_s8(vx, z), vdupq_n_s8(1), z))); }
    else if constexpr (sizeof(T) == 1) { return as<V>(vandq_u8(vcgtq_u8(neon_u8(x), vdupq_n_u8(0)), vdupq_n_u8(1))); }
    else if constexpr (sizeof(T) == 2 && std::is_signed_v<T>) { const auto vx = neon_s16(x), z = vdupq_n_s16(0); return as<V>(vbslq_s16(vcltq_s16(vx, z), vdupq_n_s16(-1), vbslq_s16(vcgtq_s16(vx, z), vdupq_n_s16(1), z))); }
    else if constexpr (sizeof(T) == 2) { return as<V>(vandq_u16(vcgtq_u16(neon_u16(x), vdupq_n_u16(0)), vdupq_n_u16(1))); }
    else if constexpr (sizeof(T) == 4 && std::is_signed_v<T>) { const auto vx = neon_s32(x), z = vdupq_n_s32(0); return as<V>(vbslq_s32(vcltq_s32(vx, z), vdupq_n_s32(-1), vbslq_s32(vcgtq_s32(vx, z), vdupq_n_s32(1), z))); }
    else if constexpr (sizeof(T) == 4) { return as<V>(vandq_u32(vcgtq_u32(neon_u32(x), vdupq_n_u32(0)), vdupq_n_u32(1))); }
    else if constexpr (std::is_signed_v<T>) { const auto vx = neon_s64(x), z = vdupq_n_s64(0); return as<V>(vbslq_s64(vcltq_s64(vx, z), vdupq_n_s64(-1), vbslq_s64(vcgtq_s64(vx, z), vdupq_n_s64(1), z))); }
    else { return as<V>(vandq_u64(vcgtq_u64(neon_u64(x), vdupq_n_u64(0)), vdupq_n_u64(1))); }
}

// --- Group 1: FpManip & Boost pairs ---
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV>
raze_nodiscard raze_always_inline V ldexp_(armneon_tag, V x, IV n) noexcept {
    const auto vx = as<nm_vec_t<T>>(x);
    if constexpr (sizeof(T) == 4) {
        const auto kc = vminq_s32(vmaxq_s32(neon_s32(n), vdupq_n_s32(-278)), vdupq_n_s32(278));
        const auto k1 = vshrq_n_s32(kc, 1), k2 = vsubq_s32(kc, k1);
        const auto k1a = vshrq_n_s32(k1, 1), k1b = vsubq_s32(k1, k1a);
        const auto k2a = vshrq_n_s32(k2, 1), k2b = vsubq_s32(k2, k2a);
        return as<V>(vmulq_f32(vmulq_f32(vmulq_f32(vmulq_f32(vx, nm_pow2i<T>(k1a)), nm_pow2i<T>(k1b)), nm_pow2i<T>(k2a)), nm_pow2i<T>(k2b)));
    }
    else {
        alignas(16) i64 bn[2]; vst1q_s64(bn, neon_s64(n));
        bn[0] = std::clamp<i64>(bn[0], -2100, 2100); bn[1] = std::clamp<i64>(bn[1], -2100, 2100);
        const auto kc = vld1q_s64(bn);
        const auto k1 = vshrq_n_s64(kc, 1), k2 = vsubq_s64(kc, k1);
        const auto k1a = vshrq_n_s64(k1, 1), k1b = vsubq_s64(k1, k1a);
        const auto k2a = vshrq_n_s64(k2, 1), k2b = vsubq_s64(k2, k2a);
        return as<V>(vmulq_f64(vmulq_f64(vmulq_f64(vmulq_f64(vx, nm_pow2i<T>(k1a)), nm_pow2i<T>(k1b)), nm_pow2i<T>(k2a)), nm_pow2i<T>(k2b)));
    }
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV = nm_ivec_t<T>>
raze_always_inline void frexp_out_(armneon_tag, V x, V& out_m, IV& out_e) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), ax = nm_abs<T>(vx);
    const auto is_spec = nm_mor<T>(nm_ceq<T>(ax, zero), nm_is_nf<T>(ax));
    nm_ivec_t<T> e; const auto m = nm_norm_pos<T>(nm_sel<T>(is_spec, nm_dup<T>(T(1)), ax), e);
    out_m = as<V>(nm_sel<T>(is_spec, vx, nm_or_sign<T>(nm_mul<T>(m, nm_dup<T>(T(0.5))), vx)));
    out_e = as<IV>(nm_seli<T>(is_spec, nm_dupi<T>(0), nm_iadd<T>(e, nm_dupi<T>(1))));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV = nm_ivec_t<T>>
raze_nodiscard raze_always_inline std::pair<V, IV> frexp_(armneon_tag, V x) noexcept { V m; IV e; frexp_out_<ISA, T>(armneon_tag{}, x, m, e); return { m, e }; }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V logb_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), inf = nm_dup<T>(std::numeric_limits<T>::infinity()), ax = nm_abs<T>(vx);
    const auto is_z = nm_ceq<T>(ax, zero), is_nf = nm_is_nf<T>(ax);
    nm_ivec_t<T> e; (void)nm_norm_pos<T>(nm_sel<T>(nm_mor<T>(is_z, is_nf), nm_dup<T>(T(1)), ax), e);
    auto r = nm_sel<T>(is_z, nm_neg<T>(inf), nm_cvt_to_f<T>(e));
    r = nm_sel<T>(nm_is_inf<T>(ax), inf, r);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, r));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV = nm_ivec_t<T>>
raze_nodiscard raze_always_inline IV ilogb_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), ax = nm_abs<T>(vx);
    const auto is_z = nm_ceq<T>(ax, zero), is_inf = nm_is_inf<T>(ax), is_nan = nm_is_nan<T>(vx);
    nm_ivec_t<T> e; (void)nm_norm_pos<T>(nm_sel<T>(nm_mor<T>(is_z, nm_mor<T>(is_inf, is_nan)), nm_dup<T>(T(1)), ax), e);
    e = nm_seli<T>(is_z, nm_dupi<T>(FP_ILOGB0), e);
    e = nm_seli<T>(is_inf, nm_dupi<T>(INT_MAX), e);
    return as<IV>(nm_seli<T>(is_nan, nm_dupi<T>(FP_ILOGBNAN), e));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_always_inline void modf_out_(armneon_tag, V x, V& out_f, V& out_i) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), ip = nm_trunc<T>(vx);
    auto fr = nm_sub<T>(vx, ip);
    fr = nm_sel<T>(nm_mor<T>(nm_ceq<T>(fr, zero), nm_is_inf<T>(vx)), nm_or_sign<T>(zero, vx), fr);
    out_f = as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, fr));
    out_i = as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, ip));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline std::pair<V, V> modf_(armneon_tag, V x) noexcept { V f, ip; modf_out_<ISA, T>(armneon_tag{}, x, f, ip); return { f, ip }; }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V fract_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), r = nm_sub<T>(vx, nm_floor<T>(vx));
    return as<V>(nm_sel<T>(nm_is_nf<T>(vx), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), nm_sel<T>(nm_ceq<T>(r, zero), zero, r)));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V nextafter_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0));
    nm_ivec_t<T> xi; if constexpr (sizeof(T) == 4) xi = vreinterpretq_s32_f32(vx); else xi = vreinterpretq_s64_f64(vx);
    const auto inc = nm_mor<T>(nm_mand<T>(nm_cgt<T>(vx, zero), nm_cgt<T>(vy, vx)), nm_mand<T>(nm_clt<T>(vx, zero), nm_clt<T>(vy, vx)));
    const auto si = nm_seli<T>(inc, nm_iadd<T>(xi, nm_dupi<T>(1)), nm_isub<T>(xi, nm_dupi<T>(1)));
    nm_vec_t<T> st; if constexpr (sizeof(T) == 4) st = vreinterpretq_f32_s32(si); else st = vreinterpretq_f64_s64(si);
    auto r = nm_sel<T>(nm_ceq<T>(vx, zero), nm_or_sign<T>(nm_dup<T>(std::numeric_limits<T>::denorm_min()), vy), st);
    r = nm_sel<T>(nm_ceq<T>(vx, vy), vy, r);
    return as<V>(nm_sel<T>(nm_mor<T>(nm_is_nan<T>(vx), nm_is_nan<T>(vy)), nm_add<T>(vx, vy), r));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V powm1_(armneon_tag, V x, V y) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), vy = as<nm_vec_t<T>>(y), zero = nm_dup<T>(T(0)), one = nm_dup<T>(T(1));
    const auto bad = nm_mor<T>(nm_mor<T>(nm_cle<T>(vx, zero), nm_is_nf<T>(vx)), nm_mor<T>(nm_ceq<T>(vy, zero), nm_is_nf<T>(vy)));
    const auto xs = nm_sel<T>(bad, one, vx), ys = nm_sel<T>(bad, one, vy);
    const auto t = nm_mul<T>(ys, as<nm_vec_t<T>>(log_<ISA, T>(armneon_tag{}, as<V>(xs))));
    const auto r = nm_sel<T>(nm_clt<T>(nm_abs<T>(t), nm_dup<T>(T(0.5))),
        as<nm_vec_t<T>>(expm1_<ISA, T>(armneon_tag{}, as<V>(t))),
        nm_sub<T>(as<nm_vec_t<T>>(pow_<ISA, T>(armneon_tag{}, as<V>(xs), as<V>(ys))), one));
    return as<V>(nm_slow_bin<T>(vx, vy, r, bad, [](T a, T b){ return cpu_scalar_powm1(a, b); }));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V log1pmx_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), zero = nm_dup<T>(T(0)), s = nm_div<T>(vx, nm_add<T>(nm_dup<T>(T(2)), vx));
    const auto sm = nm_add<T>(nm_neg<T>(nm_mul<T>(vx, s)), nm_log_poly_tail<T>(s));
    auto res = nm_sel<T>(nm_cle<T>(nm_abs<T>(vx), nm_dup<T>(T(0.35))), sm, nm_sub<T>(as<nm_vec_t<T>>(log1p_<ISA, T>(armneon_tag{}, x)), vx));
    res = nm_sel<T>(nm_ceq<T>(vx, zero), zero, res);
    res = nm_sel<T>(nm_is_inf<T>(vx), nm_dup<T>(-std::numeric_limits<T>::infinity()), res);
    res = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(T(-1))), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V>
raze_nodiscard raze_always_inline V sqrt1pm1_(armneon_tag, V x) noexcept {
    const auto vx = as<nm_vec_t<T>>(x), one = nm_dup<T>(T(1)), root = nm_sqrt<T>(nm_add<T>(one, vx));
    auto res = nm_sel<T>(nm_clt<T>(nm_abs<T>(vx), nm_dup<T>(T(0.75))), nm_div<T>(vx, nm_add<T>(root, one)), nm_sub<T>(root, one));
    res = nm_sel<T>(nm_ceq<T>(vx, nm_dup<T>(T(0))), vx, res);
    res = nm_sel<T>(nm_is_inf<T>(vx), vx, res);
    res = nm_sel<T>(nm_clt<T>(vx, nm_dup<T>(T(-1))), nm_dup<T>(std::numeric_limits<T>::quiet_NaN()), res);
    return as<V>(nm_sel<T>(nm_is_nan<T>(vx), vx, res));
}
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV>
raze_nodiscard raze_always_inline V ipow_(armneon_tag, V x, IV n) noexcept {
    constexpr sizetype N = 16 / sizeof(T);
    alignas(16) T bx[N], br[N]; alignas(16) nm_int_t<T> bn[N];
    if constexpr (sizeof(T) == 4) { vst1q_f32(bx, as<float32x4_t>(x)); vst1q_s32(bn, neon_s32(n)); }
    else { vst1q_f64(bx, as<float64x2_t>(x)); vst1q_s64(bn, neon_s64(n)); }
    for (sizetype i = 0; i < N; ++i) br[i] = cpu_scalar_ipow(bx[i], bn[i]);
    if constexpr (sizeof(T) == 4) return as<V>(vld1q_f32(br)); else return as<V>(vld1q_f64(br));
}

// --- Masked overloads ---
#define RAZE_NEON_MATH_MASK_UF(NAME)                                                                          \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask) noexcept { return neon_selectz_raw(NAME<ISA, T, Fast>(armneon_tag{}, x), mask); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask, V src) noexcept { return neon_select_raw(NAME<ISA, T, Fast>(armneon_tag{}, x), src, mask); }
#define RAZE_NEON_MATH_MASK_U(NAME)                                                                           \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask) noexcept { return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x), mask); } \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, M mask, V src) noexcept { return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x), src, mask); }
#define RAZE_NEON_MATH_MASK_BF(NAME)                                                                          \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask) noexcept { return neon_selectz_raw(NAME<ISA, T, Fast>(armneon_tag{}, x, y), mask); } \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>      \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask, V src) noexcept { return neon_select_raw(NAME<ISA, T, Fast>(armneon_tag{}, x, y), src, mask); }
#define RAZE_NEON_MATH_MASK_B(NAME)                                                                           \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask) noexcept { return neon_selectz_raw(NAME<ISA, T>(armneon_tag{}, x, y), mask); } \
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(armneon_tag, V x, V y, M mask, V src) noexcept { return neon_select_raw(NAME<ISA, T>(armneon_tag{}, x, y), src, mask); }

RAZE_NEON_MATH_MASK_UF(sin_) RAZE_NEON_MATH_MASK_UF(cos_) RAZE_NEON_MATH_MASK_UF(tan_) RAZE_NEON_MATH_MASK_UF(cot_)
RAZE_NEON_MATH_MASK_UF(sinpi_) RAZE_NEON_MATH_MASK_UF(cospi_) RAZE_NEON_MATH_MASK_UF(tanpi_) RAZE_NEON_MATH_MASK_UF(sinc_) RAZE_NEON_MATH_MASK_UF(sinc_pi_)
RAZE_NEON_MATH_MASK_UF(asin_) RAZE_NEON_MATH_MASK_UF(acos_) RAZE_NEON_MATH_MASK_UF(atan_)
RAZE_NEON_MATH_MASK_UF(exp_) RAZE_NEON_MATH_MASK_UF(exp2_) RAZE_NEON_MATH_MASK_UF(exp10_) RAZE_NEON_MATH_MASK_UF(expm1_)
RAZE_NEON_MATH_MASK_UF(log_) RAZE_NEON_MATH_MASK_UF(log2_) RAZE_NEON_MATH_MASK_UF(log10_) RAZE_NEON_MATH_MASK_UF(log1p_)
RAZE_NEON_MATH_MASK_UF(sinh_) RAZE_NEON_MATH_MASK_UF(cosh_) RAZE_NEON_MATH_MASK_UF(tanh_) RAZE_NEON_MATH_MASK_UF(cbrt_)
RAZE_NEON_MATH_MASK_UF(erf_) RAZE_NEON_MATH_MASK_UF(erfc_)
RAZE_NEON_MATH_MASK_U(asinh_) RAZE_NEON_MATH_MASK_U(acosh_) RAZE_NEON_MATH_MASK_U(atanh_)
RAZE_NEON_MATH_MASK_U(lgamma_) RAZE_NEON_MATH_MASK_U(tgamma_)
RAZE_NEON_MATH_MASK_U(deg2rad_) RAZE_NEON_MATH_MASK_U(rad2deg_)
RAZE_NEON_MATH_MASK_U(logb_) RAZE_NEON_MATH_MASK_U(fract_) RAZE_NEON_MATH_MASK_U(log1pmx_) RAZE_NEON_MATH_MASK_U(sqrt1pm1_)
RAZE_NEON_MATH_MASK_BF(atan2_) RAZE_NEON_MATH_MASK_BF(pow_)
RAZE_NEON_MATH_MASK_B(hypot_) RAZE_NEON_MATH_MASK_B(fmod_) RAZE_NEON_MATH_MASK_B(remainder_) RAZE_NEON_MATH_MASK_B(fdim_)
RAZE_NEON_MATH_MASK_B(nextafter_) RAZE_NEON_MATH_MASK_B(powm1_)

template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV, neon_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(armneon_tag, V x, IV n, M mask) noexcept { return neon_selectz_raw(ldexp_<ISA, T>(armneon_tag{}, x, n), mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV, neon_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(armneon_tag, V x, IV n, M mask, V src) noexcept { return neon_select_raw(ldexp_<ISA, T>(armneon_tag{}, x, n), src, mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV, neon_mask_type M>
raze_nodiscard raze_always_inline V ipow_(armneon_tag, V x, IV n, M mask) noexcept { return neon_selectz_raw(ipow_<ISA, T>(armneon_tag{}, x, n), mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_intrin_type IV, neon_mask_type M>
raze_nodiscard raze_always_inline V ipow_(armneon_tag, V x, IV n, M mask, V src) noexcept { return neon_select_raw(ipow_<ISA, T>(armneon_tag{}, x, n), src, mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V hypot_(armneon_tag, V x, V y, V z, M mask) noexcept { return neon_selectz_raw(hypot_<ISA, T>(armneon_tag{}, x, y, z), mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V hypot_(armneon_tag, V x, V y, V z, M mask, V src) noexcept { return neon_select_raw(hypot_<ISA, T>(armneon_tag{}, x, y, z), src, mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V lerp_(armneon_tag, V a, V b, V t, M mask) noexcept { return neon_selectz_raw(lerp_<ISA, T>(armneon_tag{}, a, b, t), mask); }
template <arch::ISA ISA, std::floating_point T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V lerp_(armneon_tag, V a, V b, V t, M mask, V src) noexcept { return neon_select_raw(lerp_<ISA, T>(armneon_tag{}, a, b, t), src, mask); }
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(armneon_tag, V a, V b, M mask) noexcept { return neon_selectz_raw(midpoint_<ISA, T>(armneon_tag{}, a, b), mask); }
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(armneon_tag, V a, V b, M mask, V src) noexcept { return neon_select_raw(midpoint_<ISA, T>(armneon_tag{}, a, b), src, mask); }
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V sign_(armneon_tag, V x, M mask) noexcept { return neon_selectz_raw(sign_<ISA, T>(armneon_tag{}, x), mask); }
template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline V sign_(armneon_tag, V x, M mask, V src) noexcept { return neon_select_raw(sign_<ISA, T>(armneon_tag{}, x), src, mask); }

template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armneon_tag, V x, M mask) noexcept { auto [s, c] = sincos_<ISA, T, Fast>(armneon_tag{}, x); return { neon_selectz_raw(s, mask), neon_selectz_raw(c, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(armneon_tag, V x, M mask, V ss, V sc) noexcept { auto [s, c] = sincos_<ISA, T, Fast>(armneon_tag{}, x); return { neon_select_raw(s, ss, mask), neon_select_raw(c, sc, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(armneon_tag, V x, M mask) noexcept { auto [s, c] = sincospi_<ISA, T, Fast>(armneon_tag{}, x); return { neon_selectz_raw(s, mask), neon_selectz_raw(c, mask) }; }
template <arch::ISA ISA, std::floating_point T, bool Fast = false, neon_intrin_type V, neon_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(armneon_tag, V x, M mask, V ss, V sc) noexcept { auto [s, c] = sincospi_<ISA, T, Fast>(armneon_tag{}, x); return { neon_select_raw(s, ss, mask), neon_select_raw(c, sc, mask) }; }

#undef RAZE_NEON_MATH_MASK_UF
#undef RAZE_NEON_MATH_MASK_U
#undef RAZE_NEON_MATH_MASK_BF
#undef RAZE_NEON_MATH_MASK_B

__RAZE_VX_NAMESPACE_END
#endif
#endif
