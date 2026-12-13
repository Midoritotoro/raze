#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>
#include <limits>
#include <type_traits>

RAZE_TEST_NAMESPACE_BEGIN

namespace {

template <class T>
void check_scalar_eq(T a, T b) {
    if constexpr (std::floating_point<T>) {
        if (std::isnan(b)) RTTS_EXPECT(std::isnan(a));
        else RTTS_EXPECT(a == b);
    }
    else {
        RTTS_EXPECT(a == b);
    }
}

template <class T>
void test_scalar_arith_for_type() {
    namespace vx = raze::vx;
    namespace opt = raze::options;

    const T a = T(17);
    const T b = T(5);
    const double src_d = 42.75;
    const long long src_ll = -19;
    const unsigned short src_us = 33;

    // bool must not satisfy arithmetic scalar ops
    static_assert(!std::invocable<decltype(vx::add), bool, bool>);
    static_assert(!std::invocable<decltype(vx::sub), bool, bool>);
    static_assert(!std::invocable<decltype(vx::mul), bool, bool>);
    static_assert(!std::invocable<decltype(vx::div), bool, bool>);
    static_assert(!std::invocable<decltype(vx::rem), bool, bool>);
    static_assert(!std::invocable<decltype(vx::neg), bool>);
    static_assert(!std::invocable<decltype(vx::vmin), bool, bool>);
    static_assert(!std::invocable<decltype(vx::vmax), bool, bool>);

    auto verify_bin = [&](auto op, T expected) {
        check_scalar_eq(op(a, b), expected);
        check_scalar_eq(op[true](a, b), expected);
        check_scalar_eq(op[false](a, b), T(0));
        check_scalar_eq(op[true][src_d](a, b), expected);
        check_scalar_eq(op[false][src_d](a, b), static_cast<T>(src_d));
        check_scalar_eq(op[opt::if_(false)](a, b), T(0));
        check_scalar_eq(op[opt::or_(false, src_us)](a, b), static_cast<T>(src_us));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
        check_scalar_eq((op[true, src_d](a, b)), expected);
        check_scalar_eq((op[false, src_d](a, b)), static_cast<T>(src_d));
        check_scalar_eq((op[false, src_ll](a, b)), static_cast<T>(src_ll));
        check_scalar_eq((op[src_us, false](a, b)), static_cast<T>(src_us));
        check_scalar_eq((op[src_us, true](a, b)), expected);
#endif
    };

    verify_bin(vx::add, static_cast<T>(a + b));
    verify_bin(vx::sub, static_cast<T>(a - b));
    verify_bin(vx::mul, static_cast<T>(a * b));
    verify_bin(vx::div, static_cast<T>(a / b));
    verify_bin(vx::vmin, (a < b) ? a : b);
    verify_bin(vx::vmax, (a > b) ? a : b);

    if constexpr (std::integral<T>) {
        verify_bin(vx::rem, static_cast<T>(a % b));
        // Masked div/rem by zero must short-circuit cleanly
        RTTS_EXPECT(vx::div[false](a, T(0)) == T(0));
        RTTS_EXPECT(vx::div[false][src_us](a, T(0)) == static_cast<T>(src_us));
        RTTS_EXPECT(vx::rem[false](a, T(0)) == T(0));
        RTTS_EXPECT(vx::rem[false][src_ll](a, T(0)) == static_cast<T>(src_ll));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
        RTTS_EXPECT((vx::div[false, src_d](a, T(0))) == static_cast<T>(src_d));
        RTTS_EXPECT((vx::rem[false, src_d](a, T(0))) == static_cast<T>(src_d));
#endif
    }

    // neg
    {
        const T expected_neg = [&]() {
            if constexpr (std::is_integral_v<T>) {
                using U = std::make_unsigned_t<T>;
                return static_cast<T>(U(0) - static_cast<U>(a));
            }
            else return static_cast<T>(-a);
        }();
        check_scalar_eq(vx::neg(a), expected_neg);
        check_scalar_eq(vx::neg[true](a), expected_neg);
        check_scalar_eq(vx::neg[false](a), T(0));
        check_scalar_eq(vx::neg[true][src_d](a), expected_neg);
        check_scalar_eq(vx::neg[false][src_d](a), static_cast<T>(src_d));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
        check_scalar_eq((vx::neg[false, src_ll](a)), static_cast<T>(src_ll));
        check_scalar_eq((vx::neg[src_us, false](a)), static_cast<T>(src_us));
#endif
    }

    // convert
    {
        RTTS_EXPECT(vx::convert<raze::i16>(a) == static_cast<raze::i16>(a));
        RTTS_EXPECT(vx::convert<raze::i16>[false](a) == raze::i16(0));
        RTTS_EXPECT(vx::convert<raze::i16>[false][src_ll](a) == static_cast<raze::i16>(src_ll));
        RTTS_EXPECT(vx::convert<raze::u8>[vx::saturated](raze::i32(999)) == raze::u8(255));
        RTTS_EXPECT(vx::convert<raze::u8>[vx::saturated][false][raze::i32(77)](raze::i32(999)) == raze::u8(77));
        struct non_arith { int v; };
        RTTS_EXPECT(vx::convert<non_arith>[vx::ignore_unsupported](a) == a);
    }
}

} // namespace

RTTS_CASE("raze::vx::scalar_arithmetic_and_options") {
    namespace vx = raze::vx;

    test_scalar_arith_for_type<raze::i8>();
    test_scalar_arith_for_type<raze::u8>();
    test_scalar_arith_for_type<raze::i16>();
    test_scalar_arith_for_type<raze::u16>();
    test_scalar_arith_for_type<raze::i32>();
    test_scalar_arith_for_type<raze::u32>();
    test_scalar_arith_for_type<raze::i64>();
    test_scalar_arith_for_type<raze::u64>();
    test_scalar_arith_for_type<raze::f32>();
    test_scalar_arith_for_type<raze::f64>();

    // Cross-type scalar arithmetic operands
    RTTS_EXPECT(vx::add(raze::i32(5), 2.5) == 7.5);
    RTTS_EXPECT(vx::sub[false][100L](raze::i32(5), 2.5) == 100.0);

    // Constexpr checks
    static_assert(vx::add(raze::i32(3), raze::i32(4)) == 7);
    static_assert(vx::add[false][99.0](raze::i32(3), raze::i32(4)) == 99);
    static_assert(vx::sub[true][99](raze::i32(10), raze::i32(3)) == 7);
    static_assert(vx::mul[false](raze::i32(3), raze::i32(4)) == 0);
    static_assert(vx::div[false][42L](raze::i32(10), raze::i32(0)) == 42);
    static_assert(vx::rem[false][42L](raze::i32(10), raze::i32(0)) == 42);
    static_assert(vx::neg[true](raze::i32(5)) == -5);
    static_assert(vx::vmin[true](raze::i32(5), raze::i32(2)) == 2);
    static_assert(vx::vmax[true](raze::i32(5), raze::i32(2)) == 5);
    static_assert(vx::convert<raze::u8>[vx::saturated][true](raze::i32(500)) == raze::u8(255));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
    static_assert((vx::add[false, 77L](raze::i32(3), raze::i32(4))) == 77);
#endif
};

RAZE_TEST_NAMESPACE_END
