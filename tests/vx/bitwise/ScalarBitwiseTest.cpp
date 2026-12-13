#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>
#include <bit>
#include <cstring>

RAZE_TEST_NAMESPACE_BEGIN

namespace {

template <class T>
bool bit_eq(T a, T b) {
    if constexpr (std::same_as<T, bool>) {
        return a == b;
    }
    else {
        using U = typename raze::IntegerForSizeof<T>::Unsigned;
        return raze::math::bit_cast<U>(a) == raze::math::bit_cast<U>(b);
    }
}

template <class T>
void test_scalar_bitwise_int() {
    namespace vx = raze::vx;
    namespace opt = raze::options;

    const T x = static_cast<T>(0x5A);
    const T y = static_cast<T>(0x3C);
    const T z = static_cast<T>(0x0F);
    const long long src_alt = 0x17;
    const double src_f = 11.25;

    auto check = [&](auto fn, T ref) {
        RTTS_EXPECT(fn(x, y) == ref);
        RTTS_EXPECT(fn[true](x, y) == ref);
        RTTS_EXPECT(fn[false](x, y) == T(0));
        RTTS_EXPECT(fn[true][src_alt](x, y) == ref);
        RTTS_EXPECT(fn[false][src_alt](x, y) == static_cast<T>(src_alt));
        RTTS_EXPECT(fn[opt::if_(false)](x, y) == T(0));
        RTTS_EXPECT(fn[opt::or_(false, src_f)](x, y) == static_cast<T>(src_f));
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
        RTTS_EXPECT((fn[true, src_alt](x, y)) == ref);
        RTTS_EXPECT((fn[false, src_alt](x, y)) == static_cast<T>(src_alt));
        RTTS_EXPECT((fn[src_alt, false](x, y)) == static_cast<T>(src_alt));
#endif
    };

    check(vx::bit_and, static_cast<T>(x & y));
    check(vx::bit_or, static_cast<T>(x | y));
    check(vx::bit_xor, static_cast<T>(x ^ y));
    check(vx::bit_andnot, static_cast<T>(x & ~y));
    check(vx::bit_notand, static_cast<T>(~x & y));

    RTTS_EXPECT(vx::bit_not(x) == static_cast<T>(~x));
    RTTS_EXPECT(vx::bit_not[false](x) == T(0));
    RTTS_EXPECT(vx::bit_not[false][src_alt](x) == static_cast<T>(src_alt));

    RTTS_EXPECT(vx::bit_shl(x, 2u) == static_cast<T>(static_cast<std::make_unsigned_t<T>>(x) << 2u));
    RTTS_EXPECT(vx::bit_shl[false][src_alt](x, 2u) == static_cast<T>(src_alt));
    RTTS_EXPECT(vx::bit_shl(x, 100u) == T(0));

    if constexpr (std::is_signed_v<T>) {
        const T neg_x = T(-16);
        RTTS_EXPECT(vx::bit_shr(neg_x, 2u) == T(-4));
        RTTS_EXPECT(vx::bit_shr(neg_x, 100u) == T(-1));
    }
    else {
        RTTS_EXPECT(vx::bit_shr(x, 2u) == static_cast<T>(x >> 2u));
        RTTS_EXPECT(vx::bit_shr(x, 100u) == T(0));
    }
    RTTS_EXPECT(vx::bit_shr[false][src_alt](x, 2u) == static_cast<T>(src_alt));

    // ternarylogic 0xCA = (x & y) | (~x & z)
    const T ref_ca = static_cast<T>((x & y) | (~x & z));
    RTTS_EXPECT(vx::ternarylogic(x, y, z, std::integral_constant<raze::u8, 0xCA>{}) == ref_ca);
    RTTS_EXPECT(vx::ternarylogic[false](x, y, z, std::integral_constant<raze::u8, 0xCA>{}) == T(0));
    RTTS_EXPECT(vx::ternarylogic[false][src_alt](x, y, z, std::integral_constant<raze::u8, 0xCA>{}) == static_cast<T>(src_alt));
}

} // namespace

RTTS_CASE("raze::vx::scalar_bitwise_and_options") {
    namespace vx = raze::vx;

    test_scalar_bitwise_int<raze::i8>();
    test_scalar_bitwise_int<raze::u8>();
    test_scalar_bitwise_int<raze::i16>();
    test_scalar_bitwise_int<raze::u16>();
    test_scalar_bitwise_int<raze::i32>();
    test_scalar_bitwise_int<raze::u32>();
    test_scalar_bitwise_int<raze::i64>();
    test_scalar_bitwise_int<raze::u64>();

    // bool bitwise + options
    RTTS_EXPECT(vx::bit_and(true, false) == false);
    RTTS_EXPECT(vx::bit_and[false][1](true, false) == true);
    RTTS_EXPECT(vx::bit_or(true, false) == true);
    RTTS_EXPECT(vx::bit_xor(true, true) == false);
    RTTS_EXPECT(vx::bit_not(true) == false);
    RTTS_EXPECT(vx::bit_not(false) == true);
    RTTS_EXPECT(vx::bit_not[false][true](true) == true);
    RTTS_EXPECT(vx::bit_andnot(true, false) == true);
    RTTS_EXPECT(vx::bit_notand(false, true) == true);
    RTTS_EXPECT(vx::ternarylogic(true, false, true, std::integral_constant<raze::u8, 0xCA>{}) == false);

    // floating-point bitwise
    {
        const raze::f32 fx = -1.5f;
        const raze::f32 fy = 2.0f;
        const raze::f32 alt = 7.5f;
        const auto bx = raze::math::bit_cast<raze::u32>(fx);
        const auto by = raze::math::bit_cast<raze::u32>(fy);
        RTTS_EXPECT(bit_eq(vx::bit_and(fx, fy), raze::math::bit_cast<raze::f32>(bx & by)));
        RTTS_EXPECT(bit_eq(vx::bit_or(fx, fy), raze::math::bit_cast<raze::f32>(bx | by)));
        RTTS_EXPECT(bit_eq(vx::bit_xor(fx, fy), raze::math::bit_cast<raze::f32>(bx ^ by)));
        RTTS_EXPECT(bit_eq(vx::bit_not(fx), raze::math::bit_cast<raze::f32>(~bx)));
        RTTS_EXPECT(bit_eq(vx::bit_shl(fx, 1u), raze::math::bit_cast<raze::f32>(bx << 1u)));
        RTTS_EXPECT(bit_eq(vx::bit_shr(fx, 1u), raze::math::bit_cast<raze::f32>(bx >> 1u)));
        RTTS_EXPECT(bit_eq(vx::bit_and[false][double(alt)](fx, fy), alt));
    }

    // Constexpr checks
    static_assert(vx::bit_and(raze::u32(0xF0), raze::u32(0x3C)) == 0x30u);
    static_assert(vx::bit_or[false][99](raze::u32(1), raze::u32(2)) == 99u);
    static_assert(vx::bit_xor[true][99](raze::u32(5), raze::u32(3)) == 6u);
    static_assert(vx::bit_not(true) == false);
    static_assert(vx::bit_andnot(raze::u8(0b1100), raze::u8(0b1010)) == 0b0100);
    static_assert(vx::bit_notand(raze::u8(0b1100), raze::u8(0b1010)) == 0b0010);
    static_assert(vx::bit_shl(raze::u32(1), 4u) == 16u);
    static_assert(vx::bit_shr(raze::i32(-8), 1u) == -4);
    static_assert(vx::ternarylogic(raze::u32(0xFF00), raze::u32(0x0FF0), raze::u32(0x00FF),
        std::integral_constant<raze::u8, 0x96>{}) == 0xF00Fu);
#if defined(__cpp_multidimensional_subscript) && (__cpp_multidimensional_subscript >= 202110L)
    static_assert((vx::bit_xor[false, 42LL](raze::u32(5), raze::u32(3))) == 42u);
#endif
};

RAZE_TEST_NAMESPACE_END
