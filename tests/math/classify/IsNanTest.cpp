#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_nan", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_nan, [](auto x) { return rtts::math_fp::ref_is_nan(x); }, 0x11001ULL);
};

RTTS_CASE("raze::math::is_nan scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_is_nan(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_nan, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_nan, ref);

    static_assert(raze::math::is_nan(std::numeric_limits<raze::f32>::quiet_NaN()));
    static_assert(!raze::math::is_nan(1.0f));
    static_assert(!raze::math::is_nan(std::numeric_limits<raze::f64>::infinity()));
    static_assert(!raze::math::is_nan[false](std::numeric_limits<raze::f64>::quiet_NaN()));
    static_assert(raze::math::is_nan[true](std::numeric_limits<raze::f64>::quiet_NaN()));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_nan, ref, 0x11002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_nan, ref, 0x11003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_nan, ref, 0x11004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_nan, ref, 0x11005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_nan), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_nan), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

