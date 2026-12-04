#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_zero", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_zero, [](auto x) { return rtts::math_fp::ref_is_zero(x); }, 0x17001ULL);
};

RTTS_CASE("raze::math::is_zero scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_is_zero(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_zero, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_zero, ref);

    static_assert(raze::math::is_zero(0.0f));
    static_assert(raze::math::is_zero(-0.0));
    static_assert(!raze::math::is_zero(std::numeric_limits<raze::f64>::denorm_min()));
    static_assert(!raze::math::is_zero[false](0.0f));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_zero, ref, 0x17002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_zero, ref, 0x17003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_zero, ref, 0x17004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_zero, ref, 0x17005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_zero), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_zero), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

