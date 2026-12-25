#include <tests/rts/rts.h>
#include <raze/algorithm/order/IsIncreasing.h>
#include <algorithm>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::is_increasing", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n);
        for (size_t i = 0; i < n; ++i) v[i] = static_cast<T>(i / 3);
        RTTS_EXPECT(raze::algorithm::is_increasing(v));
        RTTS_EXPECT(raze::algorithm::is_increasing(v.begin(), v.end()));
        RTTS_EXPECT(raze::algorithm::is_increasing[opt::fscalar](v));
        RTTS_EXPECT(raze::algorithm::is_increasing[opt::fstatic](v));
        RTTS_EXPECT(raze::algorithm::is_increasing[opt::unroll<2>](v));
        if (n >= 2) {
            v[n - 1] = T(0);
            RTTS_EQUAL(raze::algorithm::is_increasing(v), std::ranges::is_sorted(v));
            RTTS_EQUAL(raze::algorithm::is_increasing[opt::fscalar](v), std::ranges::is_sorted(v));
        }
    }
    static_assert(raze::algorithm::is_increasing(std::array<T, 4>{ T(1), T(2), T(2), T(5) }));
    static_assert(!raze::algorithm::is_increasing(std::array<T, 4>{ T(1), T(3), T(2), T(5) }));
};

RTTS_CASE("raze::algorithm::is_increasing list and projection") {
    std::list<rtts::test_item> lst{ { 1, 9 }, { 2, 1 }, { 2, 0 }, { 5, 3 } };
    RTTS_EXPECT(raze::algorithm::is_increasing(lst, &rtts::test_item::key));
    lst.back().key = 1;
    RTTS_EXPECT(!raze::algorithm::is_increasing(lst, &rtts::test_item::key));
};

