#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::trig_all", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using Mask = typename V::mask_type;
    using lim = std::numeric_limits<T>;
    constexpr size_t N = V::size();

    const std::vector<T> vals = {
        T(0.0), T(-0.0), T(0.25), T(-0.25), T(0.5), T(-0.5), T(1.0), T(-1.0),
        T(1.5707963267948966), T(-1.5707963267948966), T(3.1415926535897932), T(6.2831853071795865),
        T(10.0), T(-100.0), T(1000.0), T(8191.0), T(-8193.0), T(1e6), T(-1e8),
        lim::denorm_min(), -lim::denorm_min(), lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };

    rtts::math_fp::test_unary_ulp<V>(raze::math::sin, [](T x) { return std::sin(x); }, 4, vals, 0x41001ULL, -50.0, 50.0, true);
    rtts::math_fp::test_unary_ulp<V>(raze::math::cos, [](T x) { return std::cos(x); }, 4, vals, 0x41002ULL, -50.0, 50.0, true);
    rtts::math_fp::test_unary_ulp<V>(
        raze::math::cot,
        [](T x) {
            if (!std::isfinite(x)) return lim::quiet_NaN();
            if (x == T(0)) return std::copysign(lim::infinity(), x);
            return std::cos(x) / std::sin(x);
        },
        8, vals, 0x41003ULL, -20.0, 20.0, true);

    // sincos matches sin and cos + masks
    alignas(alignof(V)) T buf[N];
    for (size_t i = 0; i < N; ++i) buf[i] = vals[i % vals.size()];
    const V x = raze::vx::load<V>(buf);
    const Mask m = rtts::simd::make_alternating_mask<Mask>();
    const V alt(T(7.5));
    auto [s1, c1] = raze::math::sincos(x);
    auto [s2, c2] = raze::math::sincos[m](x);
    auto [s3, c3] = raze::math::sincos[m][alt](x);
    for (size_t i = 0; i < N; ++i) {
        const T es = std::sin(buf[i]);
        const T ec = std::cos(buf[i]);
        RTTS_EXPECT(rtts::math_fp::ulp_match(static_cast<T>(s1[i]), es, 4, true));
        RTTS_EXPECT(rtts::math_fp::ulp_match(static_cast<T>(c1[i]), ec, 4, true));
        RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(s2[i]), es, 4, true) : (static_cast<T>(s2[i]) == T(0)));
        RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(c2[i]), ec, 4, true) : (static_cast<T>(c2[i]) == T(0)));
        RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(s3[i]), es, 4, true) : (static_cast<T>(s3[i]) == T(7.5)));
        RTTS_EXPECT(m[i] ? rtts::math_fp::ulp_match(static_cast<T>(c3[i]), ec, 4, true) : (static_cast<T>(c3[i]) == T(7.5)));
    }
};

RAZE_TEST_NAMESPACE_END
