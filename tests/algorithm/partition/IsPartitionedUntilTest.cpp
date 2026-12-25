#include <tests/rts/rts.h>
#include <raze/algorithm/partition/IsPartitionedUntil.h>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::is_partitioned_until", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    auto pred = [](auto x) { return x > T(5); };
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n, T(1));
        for (size_t i = 0; i < n / 2; ++i) v[i] = T(9);
        RTTS_EXPECT(raze::algorithm::is_partitioned_until(v, pred) == v.end());
        RTTS_EXPECT(raze::algorithm::is_partitioned_until[opt::fscalar](v, pred) == v.end());
        if (n >= 3) {
            v[n - 1] = T(9);
            RTTS_EQUAL(raze::algorithm::is_partitioned_until(v, pred) - v.begin(), static_cast<ptrdiff_t>(n - 1));
            RTTS_EQUAL(raze::algorithm::is_partitioned_until[opt::fscalar](v, pred) - v.begin(), static_cast<ptrdiff_t>(n - 1));
        }
    }
    static_assert([]() constexpr {
        std::array<T, 5> a{ T(9), T(9), T(1), T(9), T(1) };
        return (raze::algorithm::is_partitioned_until(a, [](auto x) { return x > T(5); }) - a.begin()) == 3;
    }());
};

RTTS_CASE("raze::algorithm::is_partitioned_until list") {
    std::list<int> lst{ 9, 8, 1, 2, 7, 0 };
    auto it = raze::algorithm::is_partitioned_until(lst, [](int x) { return x > 5; });
    RTTS_EQUAL(std::distance(lst.begin(), it), 4);
};

