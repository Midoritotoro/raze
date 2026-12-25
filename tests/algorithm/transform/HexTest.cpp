#include <tests/rts/rts.h>
#include <raze/algorithm/transform/Hex.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <string>
#include <vector>

RTTS_CASE("raze::algorithm::hex bytes and sizes") {
    namespace opt = raze::options;
    constexpr const char* digits = "0123456789ABCDEF";
    for (size_t n : { size_t(0), size_t(1), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<uint8_t> in(n);
        std::string exp;
        exp.reserve(n * 2);
        for (size_t i = 0; i < n; ++i) {
            in[i] = static_cast<uint8_t>(i & 0xFF);
            exp.push_back(digits[in[i] >> 4]);
            exp.push_back(digits[in[i] & 0x0F]);
        }
        std::string o1(n * 2, '\0'), o2(n * 2, '\0');
        auto r1 = raze::algorithm::hex(in, o1.begin());
        auto r2 = raze::algorithm::hex[opt::fscalar](in.begin(), in.end(), o2.begin());
        RTTS_EXPECT(r1.in == in.end() && r1.out == o1.end());
        RTTS_EXPECT(r2.in == in.end() && r2.out == o2.end());
        RTTS_EQUAL(o1, exp);
        RTTS_EQUAL(o2, exp);
    }
    static_assert([]() constexpr {
        std::array<uint8_t, 2> in{ 0xAB, 0x0F };
        std::array<char, 4> out{};
        raze::algorithm::hex(in, out.begin());
        return out == std::array<char, 4>{ 'A', 'B', '0', 'F' };
    }());
};

RTTS_CASE("raze::algorithm::hex std::byte, multi-byte int, and back_inserter") {
    std::vector<std::byte> bs{ std::byte{0xDE}, std::byte{0xAD}, std::byte{0xBE}, std::byte{0xEF} };
    std::string out;
    raze::algorithm::hex(bs, std::back_inserter(out));
    RTTS_EQUAL(out, std::string("DEADBEEF"));

    std::vector<uint32_t> u32s{ 0x0123ABCDu };
    std::string uout(8, '\0');
    raze::algorithm::hex(u32s, uout.begin());
    RTTS_EQUAL(uout, std::string("0123ABCD"));
};

