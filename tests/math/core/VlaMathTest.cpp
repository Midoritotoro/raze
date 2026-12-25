#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/vx/DynamicSimd.h>
#include <raze/math/Math.h>

#include <cmath>
#include <cstddef>
#include <limits>
#include <vector>

RAZE_TEST_NAMESPACE_BEGIN

#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE

namespace {

template <class T>
void check_fp_near(T got, T expected, T tol) {
    if (std::isnan(expected))
        RTTS_EXPECT(std::isnan(got));
    else if (std::isinf(expected))
        RTTS_EXPECT(got == expected);
    else
        RTTS_EXPECT(std::fabs(got - expected) <= tol);
}

template <class T>
void test_vla_math_fp() {
    namespace vx = raze::vx;
    namespace math = raze::math;
    using Tag = vx::vla_tag<T>;

    const std::size_t n = static_cast<std::size_t>(vx::size<Tag>());
    std::vector<T> x(n), y(n), z(n), src(n), out(n);

    for (std::size_t i = 0; i < n; ++i) {
        const T base = static_cast<T>((static_cast<int>(i % 7) - 3) * 0.25);
        x[i] = (i % 5 == 0) ? static_cast<T>(0.5) : base;
        y[i] = static_cast<T>(1.5 + (i % 4) * 0.25);
        z[i] = static_cast<T>(-0.75 + (i % 3) * 0.5);
        src[i] = static_cast<T>(42.5);
    }

    auto vx_ = vx::load<Tag>(x.data());
    auto vy_ = vx::load<Tag>(y.data());
    auto vz_ = vx::load<Tag>(z.data());
    auto vsrc = vx::load<Tag>(src.data());
    auto m_pos = vx::is_greater(vx_, vx::zero<Tag>());
    const T tol = std::is_same_v<T, raze::f32> ? T(1e-5f) : T(1e-11);

    auto check_unary = [&](auto fn, auto ref_fn, T t) {
        vx::store(out.data(), fn(vx_));
        for (std::size_t i = 0; i < n; ++i)
            check_fp_near(out[i], static_cast<T>(ref_fn(x[i])), t);

        vx::store(out.data(), fn[m_pos, vsrc](vx_));
        for (std::size_t i = 0; i < n; ++i) {
            if (x[i] > T(0))
                check_fp_near(out[i], static_cast<T>(ref_fn(x[i])), t);
            else
                RTTS_EXPECT(out[i] == src[i]);
        }
    };

    check_unary(math::abs, [](T v) { return std::fabs(v); }, T(0));
    check_unary(math::sqrt, [](T v) { return v < T(0) ? std::numeric_limits<T>::quiet_NaN() : std::sqrt(v); }, T(1e-5));
    check_unary(math::ceil, [](T v) { return std::ceil(v); }, T(0));
    check_unary(math::floor, [](T v) { return std::floor(v); }, T(0));
    check_unary(math::trunc, [](T v) { return std::trunc(v); }, T(0));
    check_unary(math::round, [](T v) { return std::round(v); }, T(0));
    check_unary(math::nearest, [](T v) { return std::nearbyint(v); }, T(0));
    check_unary(math::sin, [](T v) { return std::sin(v); }, tol);
    check_unary(math::cos, [](T v) { return std::cos(v); }, tol);
    check_unary(math::tan, [](T v) { return std::tan(v); }, tol);
    check_unary(math::cot, [](T v) { return v == T(0) ? std::copysign(std::numeric_limits<T>::infinity(), v) : std::cos(v) / std::sin(v); }, tol);
    check_unary(math::atan, [](T v) { return std::atan(v); }, tol);
    check_unary(math::exp, [](T v) { return std::exp(v); }, tol);
    check_unary(math::exp2, [](T v) { return std::exp2(v); }, tol);
    check_unary(math::expm1, [](T v) { return std::expm1(v); }, tol);
    check_unary(math::sinh, [](T v) { return std::sinh(v); }, tol);
    check_unary(math::cosh, [](T v) { return std::cosh(v); }, tol);
    check_unary(math::tanh, [](T v) { return std::tanh(v); }, tol);
    check_unary(math::cbrt, [](T v) { return std::cbrt(v); }, tol);
    check_unary(math::log1p, [](T v) { return v <= T(-1) ? std::numeric_limits<T>::quiet_NaN() : std::log1p(v); }, tol);
    {
        std::vector<T> os(n), oc(n);
        decltype(vx_) sc_s, sc_c;
        math::sincos(vx_, sc_s, sc_c);
        vx::store(os.data(), sc_s);
        vx::store(oc.data(), sc_c);
        for (std::size_t i = 0; i < n; ++i) {
            check_fp_near(os[i], std::sin(x[i]), tol);
            check_fp_near(oc[i], std::cos(x[i]), tol);
        }
    }

    // Reciprocal & reciprocal sqrt (only on positive values for rsqrt)
    vx::store(out.data(), math::rcp(vy_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], static_cast<T>(T(1) / y[i]), tol);
    vx::store(out.data(), math::rcp[math::raw](vy_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], static_cast<T>(T(1) / y[i]), T(2e-2));

    vx::store(out.data(), math::rsqrt(vy_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], static_cast<T>(T(1) / std::sqrt(y[i])), tol);
    vx::store(out.data(), math::rsqrt[math::raw](vy_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], static_cast<T>(T(1) / std::sqrt(y[i])), T(2e-2));

    // copysign, clamp, fma, fms, fnma, fnms
    vx::store(out.data(), math::copysign(vy_, vx_));
    for (std::size_t i = 0; i < n; ++i) RTTS_EXPECT(out[i] == std::copysign(y[i], x[i]));

    vx::store(out.data(), math::clamp(vx_, T(-0.25), T(0.25)));
    for (std::size_t i = 0; i < n; ++i)
        RTTS_EXPECT(out[i] == (x[i] < T(-0.25) ? T(-0.25) : (x[i] > T(0.25) ? T(0.25) : x[i])));

    vx::store(out.data(), math::fma(vx_, vy_, vz_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], std::fma(x[i], y[i], z[i]), tol);

    vx::store(out.data(), math::fms(vx_, vy_, vz_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], std::fma(x[i], y[i], -z[i]), tol);

    vx::store(out.data(), math::fnma(vx_, vy_, vz_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], std::fma(-x[i], y[i], z[i]), tol);

    vx::store(out.data(), math::fnms(vx_, vy_, vz_));
    for (std::size_t i = 0; i < n; ++i) check_fp_near(out[i], std::fma(-x[i], y[i], -z[i]), tol);

    // Predicates: is_nan, is_inf, is_finite, is_not_finite, is_normal, is_subnormal, is_zero, signbit, is_unordered
    if (n >= 4) {
        std::vector<T> sp(n, T(1));
        sp[0] = std::numeric_limits<T>::quiet_NaN();
        sp[1] = std::numeric_limits<T>::infinity();
        sp[2] = std::numeric_limits<T>::denorm_min();
        sp[3] = T(-0.0);
        auto vsp = vx::load<Tag>(sp.data());

        RTTS_EXPECT(vx::any_of(math::is_nan(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_inf(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_not_finite(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_finite(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_normal(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_subnormal(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_zero(vsp)));
        RTTS_EXPECT(vx::any_of(math::signbit(vsp)));
        RTTS_EXPECT(vx::any_of(math::is_unordered(vsp, vy_)));
    }
}

} // namespace

#endif

RTTS_CASE("raze::math::vla_unified_math") {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    test_vla_math_fp<raze::f32>();
    test_vla_math_fp<raze::f64>();
#else
    RTTS_EXPECT(true);
#endif
};

RAZE_TEST_NAMESPACE_END

