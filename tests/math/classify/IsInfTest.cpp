#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

RTTS_CASE_TPL("raze::math::is_inf", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    rtts::math_fp::test_unary_predicate<V>(raze::math::is_inf, [](auto x) { return rtts::math_fp::ref_is_inf(x); }, 0x12001ULL);
};

RTTS_CASE("raze::math::is_inf scalar, non-native and constraints") {
    auto ref = [](auto x) { return rtts::math_fp::ref_is_inf(x); };
    rtts::math_fp::test_unary_scalar_predicate<raze::f32>(raze::math::is_inf, ref);
    rtts::math_fp::test_unary_scalar_predicate<raze::f64>(raze::math::is_inf, ref);

    static_assert(raze::math::is_inf(std::numeric_limits<raze::f32>::infinity()));
    static_assert(raze::math::is_inf(-std::numeric_limits<raze::f64>::infinity()));
    static_assert(!raze::math::is_inf(std::numeric_limits<raze::f64>::quiet_NaN()));
    static_assert(!raze::math::is_inf[false](std::numeric_limits<raze::f32>::infinity()));

    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>(raze::math::is_inf, ref, 0x12002ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>(raze::math::is_inf, ref, 0x12003ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>(raze::math::is_inf, ref, 0x12004ULL);
    rtts::math_fp::test_unary_predicate<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>(raze::math::is_inf, ref, 0x12005ULL);

    static_assert(!std::is_invocable_v<decltype(raze::math::is_inf), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_inf), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

