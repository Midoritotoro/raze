#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

namespace {
    template <class V>
    void test_rsqrt_vector() {
        using T = typename V::value_type;
        using Mask = typename V::mask_type;
        constexpr size_t N = V::size();
        const double raw_tol = (sizeof(T) == 4) ? 2.0e-3 : 2.0e-4;

        rtts::math_fp::test_unary_exact<V>(
            raze::math::rsqrt,
            [](T x) { return T(1) / std::sqrt(x); },
            rtts::math_fp::sqrt_rcp_values<T>(),
            0x22001ULL);

        alignas(alignof(V)) T arrA[N];
        alignas(alignof(V)) T arrSrc[N];
        rtts::random::generator<T> gen(0x22002ULL + sizeof(T) * 41 + N);
        const auto pos_dom = rtts::random::domain<T>::positive();
        const auto std_dom = rtts::random::domain<T>::standard();

        for (size_t trial = 0; trial < 300; ++trial) {
            gen.fill(arrA, pos_dom);
            gen.fill(arrSrc, std_dom);
            const Mask m = rtts::simd::make_random_mask<Mask>();

            const V a = raze::vx::load<V>(arrA);
            const V src = raze::vx::load<V>(arrSrc);

            const V r1 = raze::math::rsqrt[raze::math::raw](a);
            const V r2 = raze::math::rsqrt[raze::math::raw][m](a);
            const V r3 = raze::math::rsqrt[raze::math::raw][m, src](a);
            const V r4 = raze::math::rsqrt[m, src][raze::math::raw](a);

            for (size_t i = 0; i < N; ++i) {
                const T ers = T(1) / std::sqrt(arrA[i]);
                RTTS_EXPECT(rtts::math_fp::approx_match(r1[i], ers, raw_tol));
                RTTS_EXPECT(m[i] ? rtts::math_fp::approx_match(r2[i], ers, raw_tol) : rtts::math_fp::bits_match(r2[i], T(0)));
                RTTS_EXPECT(m[i] ? rtts::math_fp::approx_match(r3[i], ers, raw_tol) : rtts::math_fp::bits_match(r3[i], arrSrc[i]));
                RTTS_EXPECT(m[i] ? rtts::math_fp::approx_match(r4[i], ers, raw_tol) : rtts::math_fp::bits_match(r4[i], arrSrc[i]));
            }
        }
    }
}

RTTS_CASE_TPL("raze::math::rsqrt", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    test_rsqrt_vector<V>();
};

RTTS_CASE("raze::math::rsqrt scalar, non-native and constraints") {
    auto ref = [](auto x) { return decltype(x)(1) / std::sqrt(x); };
    rtts::math_fp::test_unary_scalar_exact<raze::f32>(raze::math::rsqrt, ref, rtts::math_fp::sqrt_rcp_values<raze::f32>());
    rtts::math_fp::test_unary_scalar_exact<raze::f64>(raze::math::rsqrt, ref, rtts::math_fp::sqrt_rcp_values<raze::f64>());
    RTTS_EXPECT(rtts::math_fp::bits_match(raze::math::rsqrt[raze::math::raw](4.0f), 0.5f));
    RTTS_EXPECT(rtts::math_fp::bits_match(raze::math::rsqrt[raze::math::raw][true, -1.0](4.0), 0.5));
    RTTS_EXPECT(rtts::math_fp::bits_match(raze::math::rsqrt[raze::math::raw][false, -1.0](4.0), -1.0));

    test_rsqrt_vector<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>();
    test_rsqrt_vector<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>();
    test_rsqrt_vector<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>();
    test_rsqrt_vector<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>();

    static_assert(!std::is_invocable_v<decltype(raze::math::rsqrt), raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::rsqrt), raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

