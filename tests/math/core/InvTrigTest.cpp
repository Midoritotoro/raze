#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::invtrig_all", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using lim = std::numeric_limits<T>;

    const std::vector<T> unit_vals = {
        T(0.0), T(-0.0), T(0.1), T(-0.1), T(0.49), T(-0.49), T(0.5), T(-0.5),
        T(0.51), T(-0.51), T(0.9), T(-0.9), T(0.999), T(-0.999), T(1.0), T(-1.0),
        T(1.5), T(-1.5), lim::denorm_min(), lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };

    rtts::math_fp::test_unary_ulp<V>(raze::math::asin, [](T x) { return std::asin(x); }, 4, unit_vals, 0x42001ULL, -0.9999, 0.9999, true);
    rtts::math_fp::test_unary_ulp<V>(raze::math::acos, [](T x) { return std::acos(x); }, 4, unit_vals, 0x42002ULL, -0.9999, 0.9999, false);

    const std::vector<T> atan_vals = {
        T(0.0), T(-0.0), T(0.2), T(-0.2), T(0.41421356), T(0.42), T(1.0), T(-1.0),
        T(2.41421356), T(2.5), T(10.0), T(-1000.0), lim::infinity(), -lim::infinity(), lim::quiet_NaN()
    };
    rtts::math_fp::test_unary_ulp<V>(raze::math::atan, [](T x) { return std::atan(x); }, 4, atan_vals, 0x42003ULL, -50.0, 50.0, true);

    const T inf = lim::infinity(), qnan = lim::quiet_NaN();
    const std::vector<std::pair<T, T>> pairs = {
        { T(0), T(0) }, { T(0), T(-0.0) }, { T(-0.0), T(0) }, { T(-0.0), T(-0.0) },
        { T(1), T(1) }, { T(1), T(-1) }, { T(-1), T(1) }, { T(-1), T(-1) },
        { T(0), T(1) }, { T(0), T(-1) }, { T(1), T(0) }, { T(-1), T(0) },
        { inf, inf }, { inf, -inf }, { -inf, inf }, { -inf, -inf },
        { inf, T(1) }, { T(1), inf }, { T(1), -inf }, { qnan, T(1) }, { T(1), qnan }
    };
    rtts::math_fp::test_binary_ulp<V>(raze::math::atan2, [](T y, T x) { return std::atan2(y, x); }, 4, pairs, 0x42004ULL, -100.0, 100.0);
};

RAZE_TEST_NAMESPACE_END

