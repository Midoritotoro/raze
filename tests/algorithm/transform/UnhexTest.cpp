#include <tests/rts/rts.h>
#include <raze/algorithm/transform/Hex.h>
#include <raze/algorithm/transform/HexLower.h>
#include <raze/algorithm/transform/Unhex.h>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

RTTS_CASE("raze::algorithm::unhex roundtrip upper, lower, and sizes") {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(7), size_t(8), size_t(15), size_t(16), size_t(31), size_t(32), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<uint8_t> bytes(n);
        for (size_t i = 0; i < n; ++i) bytes[i] = static_cast<uint8_t>((i * 53 + 7) & 0xFF);

        std::string hu(n * 2, '\0'), hl(n * 2, '\0');
        raze::algorithm::hex(bytes, hu.begin());
        raze::algorithm::hex_lower(bytes, hl.begin());

        std::vector<uint8_t> d1(n, 0), d2(n, 0), d3(n, 0);
        auto r1 = raze::algorithm::unhex(hu, d1.begin());
        auto r2 = raze::algorithm::unhex(hl, d2.begin());
        auto r3 = raze::algorithm::unhex[opt::fscalar](hu, d3.begin());
        RTTS_EXPECT(r1.ok && r1.in == hu.end() && r1.out == d1.end());
        RTTS_EXPECT(r2.ok && r2.in == hl.end() && r2.out == d2.end());
        RTTS_EXPECT(r3.ok && r3.in == hu.end() && r3.out == d3.end());
        RTTS_ALL_EQUAL(d1, bytes);
        RTTS_ALL_EQUAL(d2, bytes);
        RTTS_ALL_EQUAL(d3, bytes);
    }
    static_assert([]() constexpr {
        std::array<char, 4> in{ 'a', 'B', '0', '9' };
        std::array<uint8_t, 2> out{};
        auto r = raze::algorithm::unhex(in, out.begin());
        return r.ok && out == std::array<uint8_t, 2>{ 0xAB, 0x09 };
    }());
};

RTTS_CASE("raze::algorithm::unhex invalid chars, odd length, std::byte, and multi-byte") {
    for (size_t bad : { size_t(0), size_t(1), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(127) }) {
        std::string s(128, 'a');
        s[bad] = 'G';
        std::vector<uint8_t> out(64, 0);
        auto r = raze::algorithm::unhex(s, out.begin());
        RTTS_EXPECT(!r.ok);
        RTTS_EQUAL(r.in - s.begin(), static_cast<ptrdiff_t>(bad));
    }

    std::string odd = "48656c6";
    std::vector<uint8_t> out_odd(4, 0);
    auto ro = raze::algorithm::unhex(odd, out_odd.begin());
    RTTS_EXPECT(!ro.ok && (ro.in - odd.begin()) == 6 && (ro.out - out_odd.begin()) == 3);

    std::string bhex = "DeAdBeEf";
    std::vector<std::byte> bs(4);
    auto rb = raze::algorithm::unhex(bhex, bs.begin());
    RTTS_EXPECT(rb.ok && bs[0] == std::byte{0xDE} && bs[3] == std::byte{0xEF});

    std::vector<uint16_t> words(2);
    auto rw = raze::algorithm::unhex(bhex, words.begin());
    RTTS_EXPECT(rw.ok && words[0] == 0xDEADu && words[1] == 0xBEEFu);
};

