#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_normal", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_normal, [](auto x) { return rtts::math_fp::ref_is_normal(x); }, 0x15001ULL);
};

RTTS_CASE("raze::math::is_normal scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_is_normal(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_normal, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_normal, ref);

    static_assert(raze::math::is_normal(std::numeric_limits<raze::f32>::min()));
    static_assert(!raze::math::is_normal(0.0));
    static_assert(!raze::math::is_normal(std::numeric_limits<raze::f64>::denorm_min()));
    static_assert(!raze::math::is_normal[false](1.0f));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_normal, ref, 0x15002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_normal, ref, 0x15003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_normal, ref, 0x15004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_normal, ref, 0x15005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_normal), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_normal), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

