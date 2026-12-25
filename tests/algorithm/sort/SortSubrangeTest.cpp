#include <tests/rts/rts.h>
#include <raze/algorithm/sort/SortSubrange.h>
#include <algorithm>
#include <functional>
#include <random>
#include <vector>

RTTS_CASE("raze::algorithm::sort_subrange boundaries and fuzz") {
    std::mt19937 rng(54321u);
    for (size_t n : { size_t(0), size_t(1), size_t(5), size_t(16), size_t(64), size_t(129) }) {
        std::vector<int> base(n);
        for (size_t i = 0; i < n; ++i) base[i] = static_cast<int>(rng() % 50);
        auto sorted = base;
        std::ranges::sort(sorted);
        auto desc = base;
        std::ranges::sort(desc, std::greater<>{});

        for (auto [lo, hi] : std::vector<std::pair<size_t, size_t>>{
                 { 0, 0 }, { 0, n }, { 0, n / 2 }, { n / 2, n }, { n / 3, (2 * n) / 3 } })
        {
            auto v = base;
            raze::algorithm::sort_subrange(v, v.begin() + static_cast<ptrdiff_t>(lo), v.begin() + static_cast<ptrdiff_t>(hi));
            for (size_t i = lo; i < hi; ++i) RTTS_EQUAL(v[i], sorted[i]);

            auto vd = base;
            raze::algorithm::sort_subrange(vd, vd.begin() + static_cast<ptrdiff_t>(lo), vd.begin() + static_cast<ptrdiff_t>(hi), std::greater<>{});
            for (size_t i = lo; i < hi; ++i) RTTS_EQUAL(vd[i], desc[i]);
        }
    }
};

