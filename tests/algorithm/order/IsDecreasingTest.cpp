#include <tests/rts/rts.h>
#include <raze/algorithm/order/IsDecreasing.h>
#include <algorithm>
#include <array>
#include <functional>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::is_decreasing", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n);
        for (size_t i = 0; i < n; ++i) v[i] = static_cast<T>(std::min<size_t>(100, (n - 1 - i) / 2));
        if (n <= 200) {
            RTTS_EXPECT(raze::algorithm::is_decreasing(v));
            RTTS_EXPECT(raze::algorithm::is_decreasing(v.begin(), v.end()));
            RTTS_EXPECT(raze::algorithm::is_decreasing[opt::fscalar](v));
            RTTS_EXPECT(raze::algorithm::is_decreasing[opt::fstatic](v));
            RTTS_EXPECT(raze::algorithm::is_decreasing[opt::unroll<2>](v));
            if (n >= 2) {
                v[n - 1] = T(120);
                RTTS_EQUAL(raze::algorithm::is_decreasing(v), std::ranges::is_sorted(v, std::greater<>{}));
            }
        }
    }
    static_assert(raze::algorithm::is_decreasing(std::array<T, 4>{ T(5), T(2), T(2), T(1) }));
    static_assert(!raze::algorithm::is_decreasing(std::array<T, 4>{ T(5), T(1), T(2), T(1) }));
};

RTTS_CASE("raze::algorithm::is_decreasing list and projection") {
    std::list<rtts::test_item> lst{ { 5, 0 }, { 2, 1 }, { 2, 2 }, { 1, 3 } };
    RTTS_EXPECT(raze::algorithm::is_decreasing(lst, &rtts::test_item::key));
    lst.back().key = 3;
    RTTS_EXPECT(!raze::algorithm::is_decreasing(lst, &rtts::test_item::key));
};

