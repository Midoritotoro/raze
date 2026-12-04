#include <tests/math/FloatTestHelper.h>

RAZE_TEST_NAMESPACE_BEGIN

namespace {
    template <class V>
    void test_is_unordered_vector() {
        using T = typename V::value_type;
        using Mask = typename V::mask_type;
        constexpr size_t N = V::size();

        const auto specials = rtts::math_fp::classify_values<T>();
        alignas(alignof(V)) T arrA[N];
        alignas(alignof(V)) T arrB[N];

        auto check = [&](const Mask& m) {
            const V a = raze::vx::load<V>(arrA);
            const V b = raze::vx::load<V>(arrB);

            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered(a, b), [&](size_t i) {
                return rtts::math_fp::ref_is_nan(arrA[i]) || rtts::math_fp::ref_is_nan(arrB[i]);
            });
            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered[m](a, b), [&](size_t i) {
                return m[i] && (rtts::math_fp::ref_is_nan(arrA[i]) || rtts::math_fp::ref_is_nan(arrB[i]));
            });
            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered(a, arrB[0]), [&](size_t i) {
                return rtts::math_fp::ref_is_nan(arrA[i]) || rtts::math_fp::ref_is_nan(arrB[0]);
            });
            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered(arrA[0], b), [&](size_t i) {
                return rtts::math_fp::ref_is_nan(arrA[0]) || rtts::math_fp::ref_is_nan(arrB[i]);
            });
            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered[m](a, arrB[0]), [&](size_t i) {
                return m[i] && (rtts::math_fp::ref_is_nan(arrA[i]) || rtts::math_fp::ref_is_nan(arrB[0]));
            });
            RTTS_ALL_VALIDATE_VECTOR(raze::math::is_unordered[m](arrA[0], b), [&](size_t i) {
                return m[i] && (rtts::math_fp::ref_is_nan(arrA[0]) || rtts::math_fp::ref_is_nan(arrB[i]));
            });
        };

        for (size_t shift = 0; shift < specials.size(); ++shift) {
            for (size_t i = 0; i < N; ++i) {
                arrA[i] = specials[(i + shift) % specials.size()];
                arrB[i] = specials[(i * 3 + shift + 5) % specials.size()];
            }
            check(Mask(true));
            check(Mask(false));
            check(rtts::simd::make_alternating_mask<Mask>());
            check(rtts::simd::make_random_mask<Mask>());
        }

        std::mt19937_64 rng(0x19001ULL + sizeof(T) * 19 + N);
        rtts::random::generator<T> gen(0x19002ULL + sizeof(T) * 31 + N);

        for (size_t trial = 0; trial < 200; ++trial) {
            for (size_t i = 0; i < N; ++i) {
                arrA[i] = (rng() % 3 == 0) ? specials[rng() % specials.size()] : gen();
                arrB[i] = (rng() % 3 == 0) ? specials[rng() % specials.size()] : gen();
            }
            check(rtts::simd::make_random_mask<Mask>());
        }
    }

    template <class T>
    void test_is_unordered_scalar() {
        for (const T a : rtts::math_fp::classify_values<T>()) {
            for (const T b : rtts::math_fp::classify_values<T>()) {
                const bool expected = rtts::math_fp::ref_is_nan(a) || rtts::math_fp::ref_is_nan(b);
                RTTS_EXPECT(raze::math::is_unordered(a, b) == expected);
                RTTS_EXPECT(raze::math::is_unordered[true](a, b) == expected);
                RTTS_EXPECT(raze::math::is_unordered[false](a, b) == false);
            }
        }
    }
}

RTTS_CASE_TPL("raze::math::is_unordered", rtts::simd::all_fp_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    test_is_unordered_vector<V>();
};

RTTS_CASE("raze::math::is_unordered scalar, non-native and constraints") {
    test_is_unordered_scalar<raze::f32>();
    test_is_unordered_scalar<raze::f64>();

    static_assert(raze::math::is_unordered(std::numeric_limits<raze::f32>::quiet_NaN(), 1.0f));
    static_assert(raze::math::is_unordered(1.0f, std::numeric_limits<raze::f64>::quiet_NaN()));
    static_assert(!raze::math::is_unordered(1.0, 2.0));
    static_assert(!raze::math::is_unordered[false](std::numeric_limits<raze::f64>::quiet_NaN(), 1.0));

    test_is_unordered_vector<raze::vx::simd<raze::f32, raze::vx::fixed_abi<3>>>();
    test_is_unordered_vector<raze::vx::simd<raze::f64, raze::vx::fixed_abi<3>>>();
    test_is_unordered_vector<raze::vx::simd<raze::f32, raze::vx::fixed_abi<16>>>();
    test_is_unordered_vector<raze::vx::simd<raze::f64, raze::vx::fixed_abi<8>>>();

    static_assert(!std::is_invocable_v<decltype(raze::math::is_unordered), raze::i32, raze::i32>);
    static_assert(!std::is_invocable_v<decltype(raze::math::is_unordered), raze::vx::simd<raze::i32>, raze::vx::simd<raze::i32>>);
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

