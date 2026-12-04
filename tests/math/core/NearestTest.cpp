#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::nearest", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    rtts::math_fp::test_unary_exact<V>(raze::math::nearest, [](T x) { return std::nearbyint(x); }, rtts::math_fp::round_values<T>(), 0x25001ULL);
};

RTTS_CASE("raze::math::nearest scalar, non-native and constraints") {
    auto ref = [](auto x) { return std::nearbyint(x); };
    rtts::math_fp::test_unary_scalar_exact<raze::f32>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f32>());
    rtts::math_fp::test_unary_scalar_exact<raze::f64>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f64>());

    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f32>(), 0x25002ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f64>(), 0x25003ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f32>(), 0x25004ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::nearest, ref, rtts::math_fp::round_values<raze::f64>(), 0x25005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::nearest), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::nearest), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

