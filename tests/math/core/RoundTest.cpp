#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::round", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    rtts::math_fp::test_unary_exact<V>(raze::math::round, [](T x) { return std::round(x); }, rtts::math_fp::round_values<T>(), 0x29001ULL);
};

RTTS_CASE("raze::math::round scalar, non-native and constraints") {
    auto ref = [](auto x) { return std::round(x); };
    rtts::math_fp::test_unary_scalar_exact<raze::f32>(raze::math::round, ref, rtts::math_fp::round_values<raze::f32>());
    rtts::math_fp::test_unary_scalar_exact<raze::f64>(raze::math::round, ref, rtts::math_fp::round_values<raze::f64>());

    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::round, ref, rtts::math_fp::round_values<raze::f32>(), 0x29002ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::round, ref, rtts::math_fp::round_values<raze::f64>(), 0x29003ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::round, ref, rtts::math_fp::round_values<raze::f32>(), 0x29004ULL);
    rtts::math_fp::test_unary_exact<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::round, ref, rtts::math_fp::round_values<raze::f64>(), 0x29005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::round), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::round), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

