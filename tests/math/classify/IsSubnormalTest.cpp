#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_subnormal", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_subnormal, [](auto x) { return rtts::math_fp::ref_is_subnormal(x); }, 0x16001ULL);
};

RTTS_CASE("raze::math::is_subnormal scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_is_subnormal(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_subnormal, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_subnormal, ref);

    static_assert(raze::math::is_subnormal(std::numeric_limits<raze::f32>::denorm_min()));
    static_assert(!raze::math::is_subnormal(-0.0f));
    static_assert(!raze::math::is_subnormal(std::numeric_limits<raze::f64>::min()));
    static_assert(!raze::math::is_subnormal[false](std::numeric_limits<raze::f64>::denorm_min()));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_subnormal, ref, 0x16002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_subnormal, ref, 0x16003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_subnormal, ref, 0x16004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_subnormal, ref, 0x16005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_subnormal), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_subnormal), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

