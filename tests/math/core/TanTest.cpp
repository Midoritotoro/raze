#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::tan", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    rtts::math_fp::test_unary_exact<V>(
        raze::math::tan,
        [](T x) { return std::tan(x); },
        { T(-1.2), T(-0.5), T(-0.0), T(0.0), T(0.25), T(0.75), T(1.2), std::numeric_limits<T>::quiet_NaN() },
        0x31001ULL);
};

RTTS_CASE("raze::math::tan scalar, non-native and constraints") {
    auto ref = [](auto x) { return std::tan(x); };
    rtts::math_fp::test_unary_scalar_exact<raze::f32>(raze::math::tan, ref, { -1.2f, -0.25f, 0.0f, 0.5f, 1.1f });
    rtts::math_fp::test_unary_scalar_exact<raze::f64>(raze::math::tan, ref, { -1.2, -0.25, 0.0, 0.5, 1.1 });

    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::tan, ref, { -0.5f, 0.0f, 0.5f }, 0x31002ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::tan, ref, { -0.5, 0.0, 0.5 }, 0x31003ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::tan), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::tan), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

