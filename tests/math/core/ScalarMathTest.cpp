#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>
#include <cmath>
#include <limits>
#include <type_traits>

RAZE_TEST_NAMESPACE_BEGIN

namespace {

template <class T>
void check_near(T got, T expected, T tol) {
    if (std::isnan(expected)) RTTS_EXPECT(std::isnan(got));
    else if (std::isinf(expected)) RTTS_EXPECT(got == expected);
    else RTTS_EXPECT(std::abs(got - expected) <= tol);
}

} // namespace

RTTS_CASE("raze::math::scalar_all_ops_with_options") {
    namespace math = raze::math;

    static_assert(!std::invocable<decltype(math::abs), bool>);
    static_assert(!std::invocable<decltype(math::clamp), bool, bool, bool>);
    static_assert(!std::invocable<decltype(math::fma), bool, bool, bool>);

    const raze::f32 x32 = -1.25f;
    const raze::f32 y32 = 2.5f;
    const raze::f32 z32 = -0.5f;
    const raze::f64 alt64 = 77.5;
    const raze::i32 alt_i32 = -9;

    auto verify_unary = [&](auto fn, auto ref_fn, raze::f32 tol) {
        const raze::f32 ref = static_cast<raze::f32>(ref_fn(x32));
        check_near(fn(x32), ref, tol);
        check_near(fn[true](x32), ref, tol);
        RTTS_EXPECT(fn[false](x32) == 0.0f);
        check_near(fn[true][alt64](x32), ref, tol);
        RTTS_EXPECT(fn[false][alt64](x32) == static_cast<raze::f32>(alt64));
        RTTS_EXPECT(fn[false][alt_i32](x32) == static_cast<raze::f32>(alt_i32));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
        check_near((fn[true, alt64](x32)), ref, tol);
        RTTS_EXPECT((fn[false, alt64](x32)) == static_cast<raze::f32>(alt64));
        RTTS_EXPECT((fn[alt64, false](x32)) == static_cast<raze::f32>(alt64));
#endif
    };

    verify_unary(math::abs, [](auto v) { return std::fabs(v); }, 0.0f);
    verify_unary(math::ceil, [](auto v) { return std::ceil(v); }, 0.0f);
    verify_unary(math::floor, [](auto v) { return std::floor(v); }, 0.0f);
    verify_unary(math::trunc, [](auto v) { return std::trunc(v); }, 0.0f);
    verify_unary(math::round, [](auto v) { return std::round(v); }, 0.0f);
    verify_unary(math::nearest, [](auto v) { return std::nearbyint(v); }, 0.0f);
    verify_unary(math::rcp, [](auto v) { return 1.0f / v; }, 1e-6f);
    verify_unary(math::rcp[math::raw], [](auto v) { return 1.0f / v; }, 1e-6f);
    verify_unary(math::sin, [](auto v) { return std::sin(v); }, 1e-6f);
    verify_unary(math::cos, [](auto v) { return std::cos(v); }, 1e-6f);
    verify_unary(math::tan, [](auto v) { return std::tan(v); }, 1e-6f);
    verify_unary(math::cot, [](auto v) { return std::cos(v) / std::sin(v); }, 1e-6f);
    verify_unary(math::atan, [](auto v) { return std::atan(v); }, 1e-6f);
    verify_unary(math::exp, [](auto v) { return std::exp(v); }, 1e-6f);
    verify_unary(math::exp2, [](auto v) { return std::exp2(v); }, 1e-6f);
    verify_unary(math::expm1, [](auto v) { return std::expm1(v); }, 1e-6f);
    verify_unary(math::sinh, [](auto v) { return std::sinh(v); }, 1e-6f);
    verify_unary(math::cosh, [](auto v) { return std::cosh(v); }, 1e-6f);
    verify_unary(math::tanh, [](auto v) { return std::tanh(v); }, 1e-6f);
    verify_unary(math::cbrt, [](auto v) { return std::cbrt(v); }, 1e-6f);
    {
        auto [sc_s, sc_c] = math::sincos(x32);
        check_near(sc_s, std::sin(x32), 1e-6f);
        check_near(sc_c, std::cos(x32), 1e-6f);
        check_near(math::asin(0.5f), std::asin(0.5f), 1e-6f);
        check_near(math::acos(0.5f), std::acos(0.5f), 1e-6f);
        check_near(math::atan2(1.0f, -1.0f), std::atan2(1.0f, -1.0f), 1e-6f);
        check_near(math::log(2.5f), std::log(2.5f), 1e-6f);
        check_near(math::log2(2.5f), std::log2(2.5f), 1e-6f);
        check_near(math::log10(2.5f), std::log10(2.5f), 1e-6f);
        check_near(math::log1p(0.25f), std::log1p(0.25f), 1e-6f);
        check_near(math::pow(2.0f, 3.5f), std::pow(2.0f, 3.5f), 1e-5f);
        check_near(math::hypot(3.0f, 4.0f), 5.0f, 1e-6f);
        check_near(math::hypot(2.0f, 3.0f, 6.0f), 7.0f, 1e-6f);
    }

    // New special & utility scalar math ops
    verify_unary(math::exp10, [](auto v) { return std::pow(10.0f, v); }, 1e-5f);
    verify_unary(math::asinh, [](auto v) { return std::asinh(v); }, 1e-6f);
    verify_unary(math::erf, [](auto v) { return std::erf(v); }, 1e-6f);
    verify_unary(math::erfc, [](auto v) { return std::erfc(v); }, 1e-5f);
    verify_unary(math::sinc_pi, [](auto v) { return std::sin(v) / v; }, 1e-6f);
    verify_unary(math::sign, [](auto v) { return v > 0.0f ? 1.0f : (v < 0.0f ? -1.0f : v); }, 0.0f);
    {
        check_near(math::acosh(2.0f), std::acosh(2.0f), 1e-6f);
        check_near(math::atanh(0.5f), std::atanh(0.5f), 1e-6f);
        check_near(math::lgamma(3.5f), std::lgamma(3.5f), 1e-5f);
        check_near(math::tgamma(4.5f), std::tgamma(4.5f), 1e-4f);
        check_near(math::fmod(5.3f, 2.0f), std::fmod(5.3f, 2.0f), 1e-6f);
        check_near(math::remainder(5.3f, 2.0f), std::remainder(5.3f, 2.0f), 1e-6f);
        check_near(math::fdim(5.0f, 2.0f), 3.0f, 0.0f);
        check_near(math::fdim(2.0f, 5.0f), 0.0f, 0.0f);
        check_near(math::lerp(1.0f, 5.0f, 0.25f), 2.0f, 1e-6f);
        check_near(math::midpoint(1.0f, 5.0f), 3.0f, 1e-6f);
        RTTS_EXPECT(math::midpoint(raze::i32(1), raze::i32(4)) == 2);
        RTTS_EXPECT(math::midpoint(raze::i32(4), raze::i32(1)) == 3);
        RTTS_EXPECT(math::midpoint(raze::u32(1), raze::u32(4)) == 2u);
        RTTS_EXPECT(math::sign(raze::i32(-7)) == -1);
        RTTS_EXPECT(math::sign(raze::i32(0)) == 0);
        RTTS_EXPECT(math::sign(raze::i32(7)) == 1);
        RTTS_EXPECT(math::sign(raze::u32(0)) == 0u);
        RTTS_EXPECT(math::sign(raze::u32(9)) == 1u);
        RTTS_EXPECT(math::fmod[false][alt64](5.3f, 2.0f) == static_cast<raze::f32>(alt64));
        RTTS_EXPECT(math::lerp[false][alt64](1.0f, 5.0f, 0.25f) == static_cast<raze::f32>(alt64));
        RTTS_EXPECT(math::midpoint[false][alt_i32](1, 5) == alt_i32);
        RTTS_EXPECT(math::sign[false][alt_i32](-3) == alt_i32);
        check_near(math::pi_v<raze::f64>, 3.14159265358979323846, 1e-15);
        RTTS_EXPECT(math::pi == math::pi_v<raze::f64>);
    }

    // Domain > 0 for sqrt / rsqrt
    {
        const raze::f64 p64 = 9.0;
        RTTS_EXPECT(math::sqrt(p64) == 3.0);
        RTTS_EXPECT(math::sqrt[false](-1.0) == 0.0);
        RTTS_EXPECT(math::sqrt[false][alt_i32](-1.0) == static_cast<raze::f64>(alt_i32));
        check_near(math::rsqrt(p64), 1.0 / 3.0, 1e-12);
        RTTS_EXPECT(math::rsqrt[false][alt_i32](-1.0) == static_cast<raze::f64>(alt_i32));
        check_near(math::rsqrt[math::raw][true][alt_i32](p64), 1.0 / 3.0, 1e-12);
    }

    // copysign
    RTTS_EXPECT(math::copysign(3.5f, -1.0f) == -3.5f);
    RTTS_EXPECT(math::copysign[false][alt64](3.5f, -1.0f) == static_cast<raze::f32>(alt64));

    // clamp, min, max
    RTTS_EXPECT(math::clamp(15, 0, 10) == 10);
    RTTS_EXPECT(math::clamp[false][alt64](15, 0, 10) == 77);
    RTTS_EXPECT(math::min(raze::i32(-5), raze::u32(3)) == -5);
    RTTS_EXPECT(math::max(raze::i32(-5), raze::u32(3)) == 3u);

    // fma, fms, fnma, fnms (float + int + mixed alt)
    RTTS_EXPECT(math::fma(x32, y32, z32) == std::fma(x32, y32, z32));
    RTTS_EXPECT(math::fma[false][alt64](x32, y32, z32) == static_cast<raze::f32>(alt64));
    RTTS_EXPECT(math::fms(x32, y32, z32) == std::fma(x32, y32, -z32));
    RTTS_EXPECT(math::fms[false][alt_i32](x32, y32, z32) == static_cast<raze::f32>(alt_i32));
    RTTS_EXPECT(math::fnma(x32, y32, z32) == std::fma(-x32, y32, z32));
    RTTS_EXPECT(math::fnma[false][alt64](x32, y32, z32) == static_cast<raze::f32>(alt64));
    RTTS_EXPECT(math::fnms(x32, y32, z32) == std::fma(-x32, y32, -z32));
    RTTS_EXPECT(math::fnms[false][alt64](x32, y32, z32) == static_cast<raze::f32>(alt64));
    RTTS_EXPECT(math::fma(raze::i32(3), raze::i32(4), raze::i32(5)) == 17);
    RTTS_EXPECT(math::fms[false][alt64](raze::i32(3), raze::i32(4), raze::i32(5)) == 77);

    // Classify predicates (maskz [cond])
    const raze::f32 nan32 = std::numeric_limits<raze::f32>::quiet_NaN();
    const raze::f32 inf32 = std::numeric_limits<raze::f32>::infinity();
    const raze::f32 sub32 = std::numeric_limits<raze::f32>::denorm_min();

    RTTS_EXPECT(math::is_nan(nan32) && !math::is_nan[false](nan32));
    RTTS_EXPECT(math::is_inf(inf32) && !math::is_inf[false](inf32));
    RTTS_EXPECT(math::is_finite(x32) && !math::is_finite[false](x32));
    RTTS_EXPECT(math::is_not_finite(inf32) && !math::is_not_finite[false](inf32));
    RTTS_EXPECT(math::is_normal(x32) && !math::is_normal[false](x32));
    RTTS_EXPECT(math::is_subnormal(sub32) && !math::is_subnormal[false](sub32));
    RTTS_EXPECT(math::is_zero(-0.0f) && !math::is_zero[false](0.0f));
    RTTS_EXPECT(math::signbit(-0.0f) && !math::signbit[false](-0.0f));
    RTTS_EXPECT(math::is_unordered(nan32, x32) && !math::is_unordered[false](nan32, x32));

    // Constexpr scalar math checks
    static_assert(math::abs(raze::i32(-42)) == 42);
    static_assert(math::abs[false][99.0](raze::i32(-42)) == 99);
    static_assert(math::rcp[false][3.5f](2.0) == 3.5);
    static_assert(math::copysign[true][1.0](5.0, -2.0) == -5.0);
    static_assert(math::clamp[false][11.0](20, 0, 10) == 11);
    static_assert(math::fma[true](2, 3, 4) == 10);
    static_assert(math::is_nan(std::numeric_limits<double>::quiet_NaN()));
    static_assert(math::signbit(-0.0));
    static_assert(math::is_unordered(std::numeric_limits<float>::quiet_NaN(), 1.0f));
    static_assert(math::bit_test(true, 0));
    static_assert(!math::bit_test(false, 0));
    static_assert(math::bit_test(raze::u32(0b1010), 1));
    static_assert(!math::bit_test(raze::u32(0b1010), 2));
    static_assert(math::sign(raze::i32(-5)) == -1);
    static_assert(math::sign(raze::i32(0)) == 0);
    static_assert(math::sign(raze::i32(5)) == 1);
    static_assert(math::midpoint(raze::i32(1), raze::i32(4)) == 2);
    static_assert(math::midpoint(raze::i32(4), raze::i32(1)) == 3);
};

RAZE_TEST_NAMESPACE_END

