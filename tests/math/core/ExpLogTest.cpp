#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::exp_log_all", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using lim = std::numeric_limits<T>;

    const std::vector<T> exp_vals = {
        T(0.0), T(-0.0), T(1e-6), T(-1e-6), T(0.5), T(-0.5), T(1.0), T(-1.0),
        T(10.0), T(-10.0), T(50.0), T(-50.0), T(88.0), T(-88.0), T(-103.0), T(1000.0), T(-1000.0),
        lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::exp, [](T x) { return std::exp(x); }, 4, exp_vals, 0x43001ULL, -50.0, 50.0, false);
    rtts::math_fp::test_unary_ulp<V>(raze::math::exp2, [](T x) { return std::exp2(x); }, 4, exp_vals, 0x43002ULL, -50.0, 50.0, false);
    rtts::math_fp::test_unary_ulp<V>(raze::math::expm1, [](T x) { return std::expm1(x); }, 4, exp_vals, 0x43003ULL, -15.0, 15.0, true);

    const std::vector<T> log_vals = {
        T(0.0), T(-0.0), T(-1.0), T(-10.0), lim::denorm_min(), lim::min(),
        T(0.1), T(0.5), T(0.70710678), T(1.0), T(1.41421356), T(2.0), T(2.718281828), T(10.0),
        T(1e10), T(1e30), lim::max(), lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::log, [](T x) { return std::log(x); }, 4, log_vals, 0x43004ULL, 1e-6, 1e6, false);
    rtts::math_fp::test_unary_ulp<V>(raze::math::log2, [](T x) { return std::log2(x); }, 4, log_vals, 0x43005ULL, 1e-6, 1e6, false);
    rtts::math_fp::test_unary_ulp<V>(raze::math::log10, [](T x) { return std::log10(x); }, 4, log_vals, 0x43006ULL, 1e-6, 1e6, false);

    const std::vector<T> log1p_vals = {
        T(0.0), T(-0.0), T(-1.0), T(-2.0), T(-0.5), T(-0.3), T(-1e-6), T(1e-6),
        T(0.1), T(0.35), T(0.5), T(1.0), T(10.0), T(1e6), T(1e12),
        lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::log1p, [](T x) { return std::log1p(x); }, 4, log1p_vals, 0x43007ULL, -0.99, 100.0, true);
};

RAZE_TEST_NAMESPACE_END

