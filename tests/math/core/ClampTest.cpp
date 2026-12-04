#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::clamp", rtts::simd::all_simd_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using Mask = typename V::mask_type;
    constexpr size_t N = V::size();

    alignas(alignof(V)) T arrV[N], arrLow[N], arrHigh[N], arrSrc[N];

    for (size_t i = 0; i < N; ++i) {
        arrV[i] = T(i);
        arrLow[i] = T(N / 4);
        arrHigh[i] = T(N - N / 4 - 1);
        arrSrc[i] = T(100 + i);
    }

    V v = raze::vx::load<V>(arrV);
    V low = raze::vx::load<V>(arrLow);
    V high = raze::vx::load<V>(arrHigh);
    V src = raze::vx::load<V>(arrSrc);

    Mask m = rtts::simd::make_random_mask<Mask>();

    auto scalar_eval = [&](size_t i) {
        return raze::math::min(raze::math::max(arrV[i], arrLow[i]), arrHigh[i]);
    };

    auto r1 = raze::math::clamp(v, low, high);
    auto r2 = raze::math::clamp[m](v, low, high);
    auto r3 = raze::math::clamp[m, src](v, low, high);
    auto r4 = raze::math::clamp(v, arrLow[0], arrHigh[0]);
    auto r5 = raze::math::clamp[m, src](v, arrLow[0], arrHigh[0]);

    RTTS_ALL_VALIDATE_VECTOR(r1, [&](auto i) { return scalar_eval(i); });
    RTTS_ALL_VALIDATE_VECTOR(r2, [&](auto i) { return m[i] ? scalar_eval(i) : T(0); });
    RTTS_ALL_VALIDATE_VECTOR(r3, [&](auto i) { return m[i] ? scalar_eval(i) : arrSrc[i]; });
    RTTS_ALL_VALIDATE_VECTOR(r4, [&](auto i) { return raze::math::clamp(arrV[i], arrLow[0], arrHigh[0]); });
    RTTS_ALL_VALIDATE_VECTOR(r5, [&](auto i) { return m[i] ? raze::math::clamp(arrV[i], arrLow[0], arrHigh[0]) : arrSrc[i]; });
};

RTTS_CASE("raze::math::clamp scalar and constexpr") {
    static_assert(raze::math::clamp(5, 10, 20) == 10);
    static_assert(raze::math::clamp(15, 10, 20) == 15);
    static_assert(raze::math::clamp(25, 10, 20) == 20);
    static_assert(raze::math::clamp[false](15, 10, 20) == 0);
    static_assert(raze::math::clamp[true, -1](25, 10, 20) == 20);
    static_assert(raze::math::clamp[false, -1](25, 10, 20) == -1);
    static_assert(raze::math::clamp(-3.5, -1.0, 2.5) == -1.0);
    static_assert(raze::math::clamp[false, 42.0f](1.5f, 0.0f, 1.0f) == 42.0f);

    RTTS_EQUAL(raze::math::clamp(-5, -2, 3), -2);
    RTTS_EQUAL(raze::math::clamp(4, -2, 3), 3);
    RTTS_EQUAL(raze::math::clamp[true](1, -2, 3), 1);
    RTTS_EQUAL(raze::math::clamp[false](1, -2, 3), 0);
    const auto masked_fb = raze::math::clamp[false, 99](1, -2, 3);
    RTTS_EQUAL(masked_fb, 99);
    RTTS_EQUAL(raze::math::clamp(1.25f, 0.0f, 1.0f), 1.0f);
};

RAZE_TEST_NAMESPACE_END

