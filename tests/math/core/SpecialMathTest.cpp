#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::special_all", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using lim = std::numeric_limits<T>;
    const T inf = lim::infinity(), qnan = lim::quiet_NaN();

    // exp10
    const std::vector<T> e10_vals = {
        T(0.0), T(-0.0), T(0.5), T(-0.5), T(1.0), T(-1.0), T(2.0), T(-2.0),
        T(10.0), T(-10.0), T(30.0), T(-30.0),
        sizeof(T) == 4 ? T(39.0f) : T(309.0), sizeof(T) == 4 ? T(-46.0f) : T(-325.0),
        inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::exp10, [](T x) { return std::pow(T(10), x); }, 6, e10_vals, 0x51001ULL, -20.0, 20.0, false);

    // asinh / acosh / atanh
    const std::vector<T> asinh_vals = {
        T(0.0), T(-0.0), T(1e-6), T(-1e-6), T(0.5), T(-0.5), T(1.0), T(-1.0),
        T(10.0), T(-10.0), T(1e4), T(-1e4), T(1e10), T(-1e10), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::asinh, [](T x) { return std::asinh(x); }, 4, asinh_vals, 0x51002ULL, -50.0, 50.0, true);

    const std::vector<T> acosh_vals = {
        T(1.0), T(1.0001), T(1.5), T(2.0), T(10.0), T(1e4), T(1e10), T(0.5), T(-1.0), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::acosh, [](T x) { return std::acosh(x); }, 4, acosh_vals, 0x51003ULL, 1.0, 100.0, false);

    const std::vector<T> atanh_vals = {
        T(0.0), T(-0.0), T(1e-6), T(-1e-6), T(0.5), T(-0.5), T(0.99), T(-0.99),
        T(1.0), T(-1.0), T(1.5), T(-1.5), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::atanh, [](T x) { return std::atanh(x); }, 4, atanh_vals, 0x51004ULL, -0.99, 0.99, true);

    // erf / erfc
    const std::vector<T> erf_vals = {
        T(0.0), T(-0.0), T(0.1), T(-0.1), T(0.46875), T(-0.46875), T(0.5), T(-0.5),
        T(1.0), T(-1.0), T(2.0), T(-2.0), T(3.99), T(4.0), T(4.01), T(-4.01),
        T(6.0), T(-6.0), T(10.0), T(-10.0), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::erf, [](T x) { return std::erf(x); }, 6, erf_vals, 0x51005ULL, -6.0, 6.0, true);
    rtts::math_fp::test_unary_ulp<V>(raze::math::erfc, [](T x) { return std::erfc(x); }, 8, erf_vals, 0x51006ULL, -4.0, 6.0, false);

    // lgamma / tgamma
    const std::vector<T> lg_vals = {
        T(0.5), T(1.0), T(2.0), T(2.5), T(3.0), T(5.0), T(10.0), T(25.5), T(100.0),
        T(0.0), T(-0.5), T(-1.0), T(-2.0), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::lgamma, [](T x) { return std::lgamma(x); }, 128, lg_vals, 0x51007ULL, 2.5, 100.0, false);

    const std::vector<T> tg_vals = {
        T(0.5), T(1.0), T(1.5), T(2.0), T(3.0), T(4.0), T(5.0), T(10.0), T(20.0),
        sizeof(T) == 4 ? T(30.0f) : T(100.0), T(0.0), T(-0.5), T(-1.0), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::tgamma, [](T x) { return std::tgamma(x); }, 128, tg_vals, 0x51008ULL, 0.5, sizeof(T) == 4 ? 30.0 : 100.0, false);

    // sinc_pi
    const std::vector<T> sinc_vals = {
        T(0.0), T(-0.0), T(1e-6), T(-1e-6), T(1e-3), T(-1e-3), T(0.5), T(-0.5),
        T(1.0), T(3.1415926535897932), T(10.0), T(-25.0), inf, -inf, qnan
    };
    rtts::math_fp::test_unary_ulp<V>(
        raze::math::sinc_pi,
        [](T x) { return raze::vx::cpu_scalar_sinc_pi(x); },
        4, sinc_vals, 0x51009ULL, -20.0, 20.0, false);
};

RAZE_TEST_NAMESPACE_END
