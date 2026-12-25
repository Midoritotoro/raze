#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::hyperbolic_power_all", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using lim = std::numeric_limits<T>;

    const std::vector<T> hyp_vals = {
        T(0.0), T(-0.0), T(1e-6), T(-1e-6), T(0.5), T(-0.5), T(1.0), T(-1.0),
        T(5.0), T(-5.0), T(10.0), T(-10.0), T(25.0), T(-25.0),
        sizeof(T) == 4 ? T(89.0f) : T(710.0), sizeof(T) == 4 ? T(-89.0f) : T(-710.0),
        lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::sinh, [](T x) { return std::sinh(x); }, 8, hyp_vals, 0x44001ULL, -20.0, 20.0, true);
    rtts::math_fp::test_unary_ulp<V>(raze::math::cosh, [](T x) { return std::cosh(x); }, 8, hyp_vals, 0x44002ULL, -20.0, 20.0, false);
    rtts::math_fp::test_unary_ulp<V>(raze::math::tanh, [](T x) { return std::tanh(x); }, 4, hyp_vals, 0x44003ULL, -20.0, 20.0, true);

    const std::vector<T> cbrt_vals = {
        T(0.0), T(-0.0), T(1.0), T(-1.0), T(8.0), T(-8.0), T(27.0), T(-27.0), T(1000.0), T(-0.125),
        lim::denorm_min(), -lim::denorm_min(), lim::min(), lim::max(), lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::cbrt, [](T x) { return std::cbrt(x); }, 4, cbrt_vals, 0x44004ULL, -1000.0, 1000.0, true);

    const T inf = lim::infinity(), qnan = lim::quiet_NaN();
    const T big = sizeof(T) == 4 ? T(1e38f) : T(1e300);
    const T tiny = sizeof(T) == 4 ? T(1e-38f) : T(1e-300);
    const std::vector<std::pair<T, T>> hypot_pairs = {
        { T(0), T(0) }, { T(-0.0), T(0) }, { T(3), T(4) }, { T(-3), T(-4) },
        { big, big }, { tiny, tiny }, { inf, qnan }, { qnan, inf }, { qnan, T(1) }, { -inf, T(2) }
    };
    rtts::math_fp::test_binary_ulp<V>(raze::math::hypot, [](T x, T y) { return std::hypot(x, y); }, 4, hypot_pairs, 0x44005ULL, -100.0, 100.0);

    const std::vector<std::pair<T, T>> pow_pairs = {
        { T(2), T(3) }, { T(2), T(-3) }, { T(2), T(0.5) }, { T(10), T(4) },
        { T(0), T(0) }, { T(0), T(2) }, { T(0), T(-1) }, { T(-2), T(3) }, { T(-2), T(0.5) },
        { T(1), inf }, { inf, T(2) }, { inf, T(-2) }, { qnan, T(2) }, { T(2), qnan }
    };
    rtts::math_fp::test_binary_ulp<V>(raze::math::pow, [](T x, T y) { return std::pow(x, y); }, 8, pow_pairs, 0x44006ULL, 0.1, 10.0);
};

RAZE_TEST_NAMESPACE_END

