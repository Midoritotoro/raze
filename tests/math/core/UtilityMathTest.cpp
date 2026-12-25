#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::utility_fp", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using Mask = typename V::mask_type;
    using lim = std::numeric_limits<T>;
    constexpr size_t N = V::size();
    const T inf = lim::infinity(), qnan = lim::quiet_NaN();

    // fmod / remainder / fdim
    const std::vector<std::pair<T, T>> rem_pairs = {
        { T(5.5), T(2.0) }, { T(-5.5), T(2.0) }, { T(5.5), T(-2.0) }, { T(-5.5), T(-2.0) },
        { T(4.0), T(2.0) }, { T(-4.0), T(2.0) }, { T(0.0), T(2.0) }, { T(-0.0), T(2.0) },
        { T(5.0), T(0.0) }, { inf, T(2.0) }, { T(2.0), inf }, { qnan, T(2.0) }, { T(2.0), qnan }
    };
    rtts::math_fp::test_binary_ulp<V>(raze::math::fmod, [](T x, T y) { return std::fmod(x, y); }, 0, rem_pairs, 0x52001ULL, -100.0, 100.0);
    rtts::math_fp::test_binary_ulp<V>(raze::math::remainder, [](T x, T y) { return std::remainder(x, y); }, 0, rem_pairs, 0x52002ULL, -100.0, 100.0);
    rtts::math_fp::test_binary_ulp<V>(raze::math::fdim, [](T x, T y) { return std::fdim(x, y); }, 0, rem_pairs, 0x52003ULL, -100.0, 100.0);

    // 3-arg hypot(x, y, z)
    {
        const T big = sizeof(T) == 4 ? T(1e38f) : T(1e300);
        const T tiny = sizeof(T) == 4 ? T(1e-38f) : T(1e-300);
        alignas(alignof(V)) T bx[N], by[N], bz[N], bs[N];
        for (size_t i = 0; i < N; ++i) {
            if (i % 4 == 0) { bx[i] = T(2); by[i] = T(3); bz[i] = T(6); }
            else if (i % 4 == 1) { bx[i] = big; by[i] = big; bz[i] = big; }
            else if (i % 4 == 2) { bx[i] = tiny; by[i] = tiny; bz[i] = tiny; }
            else { bx[i] = inf; by[i] = qnan; bz[i] = T(1); }
            bs[i] = T(99);
        }
        const V vx = raze::vx::load<V>(bx), vy = raze::vx::load<V>(by), vz = raze::vx::load<V>(bz), vs = raze::vx::load<V>(bs);
        const Mask m = rtts::simd::make_alternating_mask<Mask>();
        const V r1 = raze::math::hypot(vx, vy, vz);
        const V r2 = raze::math::hypot[m](vx, vy, vz);
        const V r3 = raze::math::hypot[m][vs](vx, vy, vz);
        for (size_t i = 0; i < N; ++i) {
            if (i % 4 == 3) {
                // IEEE-754 (C99 F.9.4.3 / P0030R1): hypot(Inf, NaN, 1) == +Inf
                // (older UCRT std::hypot 3-arg returns NaN here).
                RTTS_EXPECT(static_cast<T>(r1[i]) == inf);
                RTTS_EXPECT(m[i] ? (static_cast<T>(r2[i]) == inf) : (static_cast<T>(r2[i]) == T(0)));
                RTTS_EXPECT(m[i] ? (static_cast<T>(r3[i]) == inf) : (static_cast<T>(r3[i]) == T(99)));
                continue;
            }
            const T e = std::hypot(bx[i], by[i], bz[i]);
            RTTS_EXPECT(rtts::math_fp::ulp_match(static_cast<T>(r1[i]), e, 4, false));
            RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(r2[i]), e, 4, false) : (static_cast<T>(r2[i]) == T(0)));
            RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(r3[i]), e, 4, false) : (static_cast<T>(r3[i]) == T(99)));
        }
    }

    // lerp(a, b, t)
    {
        alignas(alignof(V)) T ba[N], bb[N], bt[N], bs[N];
        for (size_t i = 0; i < N; ++i) {
            ba[i] = T(-2.0) + T(i);
            bb[i] = T(10.0) - T(i);
            bt[i] = (i % 4 == 0) ? T(0.0) : (i % 4 == 1) ? T(1.0) : (i % 4 == 2) ? T(0.25) : T(1.5);
            bs[i] = T(77);
        }
        const V va = raze::vx::load<V>(ba), vb = raze::vx::load<V>(bb), vt = raze::vx::load<V>(bt), vs = raze::vx::load<V>(bs);
        const Mask m = rtts::simd::make_alternating_mask<Mask>();
        const V r1 = raze::math::lerp(va, vb, vt);
        const V r2 = raze::math::lerp[m](va, vb, vt);
        const V r3 = raze::math::lerp[m][vs](va, vb, vt);
        for (size_t i = 0; i < N; ++i) {
            const T e = std::lerp(ba[i], bb[i], bt[i]);
            RTTS_EXPECT(rtts::math_fp::ulp_match(static_cast<T>(r1[i]), e, 2, false));
            RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(r2[i]), e, 2, false) : (static_cast<T>(r2[i]) == T(0)));
            RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(r3[i]), e, 2, false) : (static_cast<T>(r3[i]) == T(77)));
        }
    }

    // midpoint (FP)
    const std::vector<std::pair<T, T>> mp_pairs = {
        { T(1), T(3) }, { T(3), T(1) }, { T(-5), T(5) }, { lim::max(), lim::max() },
        { lim::max(), lim::lowest() }, { lim::denorm_min(), T(1) }, { T(1), lim::denorm_min() },
        { lim::denorm_min(), lim::denorm_min() }
    };
    rtts::math_fp::test_binary_ulp<V>(raze::math::midpoint, [](T a, T b) { return std::midpoint(a, b); }, 1, mp_pairs, 0x52004ULL, -100.0, 100.0);

    // sign (FP)
    const std::vector<T> sgn_vals = { T(-10.0), T(-0.0), T(0.0), T(10.0), inf, -inf, qnan };
    rtts::math_fp::test_unary_exact<V>(raze::math::sign, [](T x) { return raze::vx::cpu_scalar_sign(x); }, sgn_vals, 0x52005ULL);

    // Regression: pow(1.0, huge) must equal 1.0 even on non-FMA3 SSE2
    {
        const T huge = sizeof(T) == 4 ? T(1e35f) : T(1e301);
        const V r = raze::math::pow(V(T(1)), V(huge));
        for (size_t i = 0; i < N; ++i) RTTS_EXPECT(static_cast<T>(r[i]) == T(1));
    }
};

RTTS_CASE_TPL("raze::math::midpoint_and_sign_int", rtts::simd::all_simd_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    if constexpr (std::floating_point<T>) {
        RTTS_EXPECT(true);
        return;
    }
    else {
    using Mask = typename V::mask_type;
    using lim = std::numeric_limits<T>;
    constexpr size_t N = V::size();

    alignas(alignof(V)) T ba[N], bb[N], bs[N];
    const T vals[] = { lim::min(), lim::max(), T(0), T(1), T(2), T(5),
        std::is_signed_v<T> ? T(-1) : T(10), std::is_signed_v<T> ? T(-5) : T(11) };
    for (size_t i = 0; i < N; ++i) {
        ba[i] = vals[i % 8];
        bb[i] = vals[(i + 3) % 8];
        bs[i] = T(7);
    }
    const V va = raze::vx::load<V>(ba), vb = raze::vx::load<V>(bb), vs = raze::vx::load<V>(bs);
    const Mask m = rtts::simd::make_alternating_mask<Mask>();

    const V mp1 = raze::math::midpoint(va, vb);
    const V mp2 = raze::math::midpoint[m](va, vb);
    const V mp3 = raze::math::midpoint[m][vs](va, vb);
    const V sg1 = raze::math::sign(va);
    const V sg2 = raze::math::sign[m](va);
    const V sg3 = raze::math::sign[m][vs](va);
    for (size_t i = 0; i < N; ++i) {
        const T em = std::midpoint(ba[i], bb[i]);
        const T es = raze::vx::cpu_scalar_sign(ba[i]);
        RTTS_EXPECT(static_cast<T>(mp1[i]) == em);
        RTTS_EXPECT(static_cast<T>(mp2[i]) == (m[i] ? em : T(0)));
        RTTS_EXPECT(static_cast<T>(mp3[i]) == (m[i] ? em : T(7)));
        RTTS_EXPECT(static_cast<T>(sg1[i]) == es);
        RTTS_EXPECT(static_cast<T>(sg2[i]) == (m[i] ? es : T(0)));
        RTTS_EXPECT(static_cast<T>(sg3[i]) == (m[i] ? es : T(7)));
    }
    }
};

RTTS_CASE("raze::math::constants_and_sat64_regressions") {
    static_assert(raze::math::pi > 3.14159265 && raze::math::pi < 3.14159266);
    static_assert(raze::math::two_pi > 6.28318530 && raze::math::two_pi < 6.28318531);
    static_assert(raze::math::half_pi > 1.57079632 && raze::math::half_pi < 1.57079633);
    static_assert(raze::math::quarter_pi > 0.78539816 && raze::math::quarter_pi < 0.78539817);
    static_assert(raze::math::sqrt2_v<float> > 1.414213f && raze::math::sqrt2_v<float> < 1.414214f);
    static_assert(raze::math::egamma > 0.5772156 && raze::math::egamma < 0.5772157);
    static_assert(raze::math::phi > 1.6180339 && raze::math::phi < 1.6180340);

    // Regression: single-saturation fused 64-bit fma_sat / fms_sat
    constexpr auto i64max = std::numeric_limits<raze::i64>::max();
    constexpr auto u64max = std::numeric_limits<raze::u64>::max();
    static_assert(raze::math::fma[raze::math::saturated](i64max, raze::i64(2), -i64max) == i64max);
    static_assert(raze::math::fms[raze::math::saturated](i64max, raze::i64(2), i64max) == i64max);
    static_assert(raze::math::fms[raze::math::saturated](u64max, raze::u64(2), u64max) == u64max);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

