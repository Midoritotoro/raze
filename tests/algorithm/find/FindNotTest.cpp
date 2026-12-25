#include <tests/rts/rts.h>
#include <raze/algorithm/find/FindNot.h>
#include <algorithm>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::find_not", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n, T(4));
        RTTS_EXPECT(raze::algorithm::find_not(v, T(4)) == v.end());
        RTTS_EXPECT(raze::algorithm::find_not[opt::fscalar](v, T(4)) == v.end());
        RTTS_EXPECT(raze::algorithm::find_not[opt::fstatic](v, T(4)) == v.end());
        RTTS_EXPECT(raze::algorithm::find_not[opt::unroll<2>](v, T(4)) == v.end());
        if (n > 0) {
            for (size_t pos : { size_t(0), n / 2, n - 1 }) {
                auto m = v;
                m[pos] = T(9);
                RTTS_EQUAL(raze::algorithm::find_not(m, T(4)) - m.begin(), static_cast<ptrdiff_t>(pos));
                RTTS_EQUAL(raze::algorithm::find_not(m.begin(), m.end(), T(4)) - m.begin(), static_cast<ptrdiff_t>(pos));
                RTTS_EQUAL(raze::algorithm::find_not[opt::fscalar](m, T(4)) - m.begin(), static_cast<ptrdiff_t>(pos));
            }
        }
    }
    static_assert([]() constexpr {
        std::array<T, 4> a{ T(5), T(5), T(2), T(5) };
        return (raze::algorithm::find_not(a, T(5)) - a.begin()) == 2;
    }());
};

RTTS_CASE("raze::algorithm::find_not list and projection") {
    std::list<rtts::test_item> lst{ { 5, 0 }, { 5, 1 }, { 8, 2 }, { 5, 3 } };
    auto it = raze::algorithm::find_not(lst, 5, &rtts::test_item::key);
    RTTS_EXPECT(it != lst.end() && it->payload == 2);
};

