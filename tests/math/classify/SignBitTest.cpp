#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::signbit", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::signbit, [](auto x) { return rtts::math_fp::ref_signbit(x); }, 0x18001ULL);
};

RTTS_CASE("raze::math::signbit scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_signbit(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::signbit, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::signbit, ref);

    static_assert(raze::math::signbit(-0.0f));
    static_assert(!raze::math::signbit(0.0));
    static_assert(raze::math::signbit(-std::numeric_limits<raze::f64>::infinity()));
    static_assert(!raze::math::signbit[false](-1.0f));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::signbit, ref, 0x18002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::signbit, ref, 0x18003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::signbit, ref, 0x18004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::signbit, ref, 0x18005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::signbit), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::signbit), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

