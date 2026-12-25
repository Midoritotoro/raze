#include <tests/rts/rts.h>
#include <raze/algorithm/sort/PartitionSubrange.h>
#include <algorithm>
#include <functional>
#include <random>
#include <vector>

RTTS_CASE("raze::algorithm::partition_subrange boundaries and fuzz") {
    std::mt19937 rng(12345u);
    for (size_t n : { size_t(0), size_t(1), size_t(5), size_t(16), size_t(64), size_t(129) }) {
        std::vector<int> base(n);
        for (size_t i = 0; i < n; ++i) base[i] = static_cast<int>(rng() % 30);
        auto sorted = base;
        std::ranges::sort(sorted);

        for (auto [lo, hi] : std::vector<std::pair<size_t, size_t>>{
                 { 0, 0 }, { 0, n }, { 0, n / 2 }, { n / 2, n }, { n / 3, (2 * n) / 3 } })
        {
            auto v = base;
            raze::algorithm::partition_subrange(v, v.begin() + static_cast<ptrdiff_t>(lo), v.begin() + static_cast<ptrdiff_t>(hi));
            if (lo < hi) {
                for (size_t i = 0; i < lo; ++i) RTTS_EXPECT(v[i] <= sorted[lo]);
                for (size_t i = lo; i < hi; ++i) RTTS_EXPECT(v[i] >= sorted[lo] && v[i] <= sorted[hi - 1]);
                for (size_t i = hi; i < n; ++i) RTTS_EXPECT(v[i] >= sorted[hi - 1]);
            }
            std::ranges::sort(v);
            RTTS_ALL_EQUAL(v, sorted);
        }
    }
};

