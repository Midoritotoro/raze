#include <tests/rts/rts.h>
#include <raze/algorithm/numeric/IotaN.h>
#include <array>
#include <iterator>
#include <numeric>
#include <vector>

namespace {
    using int_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t>;
}

RTTS_CASE_TPL("raze::algorithm::iota_n", int_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    using U = std::make_unsigned_t<T>;
    for (size_t n : { size_t(0), size_t(1), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> a(n), b(n), exp(n);
        T cur = static_cast<T>(100);
        for (size_t i = 0; i < n; ++i) {
            exp[i] = cur;
            cur = static_cast<T>(static_cast<U>(cur) + U(1));
        }
        auto ra = raze::algorithm::iota_n(a.begin(), n, static_cast<T>(100));
        auto rb = raze::algorithm::iota_n[opt::fscalar](b.begin(), n, static_cast<T>(100));
        RTTS_EXPECT(ra.out == a.end() && ra.value == cur);
        RTTS_EXPECT(rb.out == b.end() && rb.value == cur);
        RTTS_ALL_EQUAL(a, exp);
        RTTS_ALL_EQUAL(b, exp);
    }
    static_assert([]() constexpr {
        std::array<T, 4> a{};
        auto r = raze::algorithm::iota_n(a.begin(), 4, T(10));
        return r.out == a.end() && r.value == T(14) && a == std::array<T, 4>{ T(10), T(11), T(12), T(13) };
    }());
};

RTTS_CASE("raze::algorithm::iota_n non-positive and back_inserter") {
    std::vector<int> v{ 42, 43 };
    auto r0 = raze::algorithm::iota_n(v.begin(), -5, 10);
    RTTS_EXPECT(r0.out == v.begin() && r0.value == 10 && v[0] == 42);

    std::vector<int> out;
    auto rb = raze::algorithm::iota_n(std::back_inserter(out), 5, 7);
    (void)rb;
    RTTS_ALL_EQUAL(out, (std::vector<int>{ 7, 8, 9, 10, 11 }));
};

