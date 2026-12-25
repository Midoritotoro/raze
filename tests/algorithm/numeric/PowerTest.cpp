#include <tests/rts/rts.h>
#include <raze/algorithm/numeric/Power.h>
#include <array>
#include <functional>

namespace {
    struct Mat2 {
        int a, b, c, d;
        constexpr bool operator==(const Mat2&) const = default;
    };
    struct Mat2Mul {
        constexpr Mat2 operator()(const Mat2& x, const Mat2& y) const noexcept {
            return { x.a * y.a + x.b * y.c, x.a * y.b + x.b * y.d,
                     x.c * y.a + x.d * y.c, x.c * y.b + x.d * y.d };
        }
    };
}

RTTS_CASE("raze::algorithm::power basic, custom monoid, and matrix") {
    static_assert(raze::algorithm::power(2, 0) == 1);
    static_assert(raze::algorithm::power(2, 1) == 2);
    static_assert(raze::algorithm::power(2, 10) == 1024);
    static_assert(raze::algorithm::power(3, 13) == 1594323);
    static_assert(raze::algorithm::power(5, 0, std::plus<>{}, 0) == 0);
    static_assert(raze::algorithm::power(5, 7, std::plus<>{}, 0) == 35);

    RTTS_EQUAL(raze::algorithm::power(2, 30), 1 << 30);
    RTTS_EQUAL(raze::algorithm::power(2.5, 2), 6.25);
    RTTS_EQUAL(raze::algorithm::power(3, 4, std::multiplies<>{}), 81);
    RTTS_EQUAL(raze::algorithm::power(3, 0, std::multiplies<>{}), 1);

    // Fibonacci via 2x2 matrix exponentiation: F(10) = 55
    constexpr Mat2 fib_base{ 1, 1, 1, 0 };
    constexpr Mat2 fib_id{ 1, 0, 0, 1 };
    constexpr Mat2 fib10 = raze::algorithm::power(fib_base, 10, Mat2Mul{}, fib_id);
    static_assert(fib10.b == 55);
    RTTS_EQUAL(fib10.b, 55);
};

