#include <tests/rts/rts.h>
#include <raze/algorithm/order/IsStrictlyDecreasing.h>
#include <array>
#include <limits>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::is_strictly_decreasing", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(120) }) {
        std::vector<T> v(n);
        for (size_t i = 0; i < n; ++i) v[i] = static_cast<T>(n - 1 - i);
        RTTS_EXPECT(raze::algorithm::is_strictly_decreasing(v));
        RTTS_EXPECT(raze::algorithm::is_strictly_decreasing(v.begin(), v.end()));
        RTTS_EXPECT(raze::algorithm::is_strictly_decreasing[opt::fscalar](v));
        RTTS_EXPECT(raze::algorithm::is_strictly_decreasing[opt::fstatic](v));
        RTTS_EXPECT(raze::algorithm::is_strictly_decreasing[opt::unroll<2>](v));
        if (n >= 2) {
            auto dup = v;
            dup[n - 1] = dup[n - 2];
            RTTS_EXPECT(!raze::algorithm::is_strictly_decreasing(dup));
            RTTS_EXPECT(!raze::algorithm::is_strictly_decreasing[opt::fscalar](dup));
        }
    }
    static_assert(raze::algorithm::is_strictly_decreasing(std::array<T, 4>{ T(4), T(3), T(2), T(1) }));
    static_assert(!raze::algorithm::is_strictly_decreasing(std::array<T, 4>{ T(4), T(3), T(3), T(1) }));
};

RTTS_CASE("raze::algorithm::is_strictly_decreasing NaN and list") {
    double nan = std::numeric_limits<double>::quiet_NaN();
    std::vector<double> v(32);
    for (size_t i = 0; i < v.size(); ++i) v[i] = static_cast<double>(100 - i);
    v[17] = nan;
    RTTS_EXPECT(!raze::algorithm::is_strictly_decreasing(v));
    RTTS_EXPECT(!raze::algorithm::is_strictly_decreasing[raze::options::fscalar](v));

    std::list<int> lst{ 9, 5, 3, 1 };
    RTTS_EXPECT(raze::algorithm::is_strictly_decreasing(lst));
    lst.push_back(1);
    RTTS_EXPECT(!raze::algorithm::is_strictly_decreasing(lst));
};

