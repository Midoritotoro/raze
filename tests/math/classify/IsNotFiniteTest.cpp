#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_not_finite", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_not_finite, [](auto x) { return !rtts::math_fp::ref_is_finite(x); }, 0x14001ULL);
};

RTTS_CASE("raze::math::is_not_finite scalar, non-native and constraints") {
    auto ref = [](auto x) { return !rtts::math_fp::ref_is_finite(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_not_finite, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_not_finite, ref);

    static_assert(!raze::math::is_not_finite(42.0f));
    static_assert(raze::math::is_not_finite(std::numeric_limits<raze::f64>::infinity()));
    static_assert(raze::math::is_not_finite(std::numeric_limits<raze::f32>::quiet_NaN()));
    static_assert(!raze::math::is_not_finite[false](std::numeric_limits<raze::f64>::infinity()));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_not_finite, ref, 0x14002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_not_finite, ref, 0x14003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_not_finite, ref, 0x14004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_not_finite, ref, 0x14005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_not_finite), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_not_finite), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

