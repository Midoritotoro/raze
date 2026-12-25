#include <tests/rts/rts.h>
#include <raze/algorithm/order/ApplyPermutation.h>
#include <algorithm>
#include <memory>
#include <numeric>
#include <random>
#include <vector>

RTTS_CASE("raze::algorithm::apply_permutation stack and heap bitset") {
    for (size_t n : { size_t(0), size_t(1), size_t(5), size_t(64), size_t(1024), size_t(1100) }) {
        std::vector<int> orig(n), idx(n);
        std::iota(orig.begin(), orig.end(), 100);
        std::iota(idx.begin(), idx.end(), 0);
        std::mt19937 rng(42u + static_cast<unsigned>(n));
        std::shuffle(idx.begin(), idx.end(), rng);
        const auto idx_copy = idx;

        auto v = orig;
        raze::algorithm::apply_permutation(v, idx);
        RTTS_ALL_EQUAL(idx, idx_copy);
        for (size_t i = 0; i < n; ++i)
            RTTS_EQUAL(v[i], orig[static_cast<size_t>(idx[i])]);
    }
};

RTTS_CASE("raze::algorithm::apply_permutation move-only") {
    std::vector<std::unique_ptr<int>> items;
    for (int x : { 10, 20, 30, 40, 50 }) items.push_back(std::make_unique<int>(x));
    const std::vector<size_t> idx{ 4, 2, 0, 3, 1 };
    raze::algorithm::apply_permutation(items.begin(), items.end(), idx.begin(), idx.end());
    RTTS_EQUAL(*items[0], 50);
    RTTS_EQUAL(*items[1], 30);
    RTTS_EQUAL(*items[2], 10);
    RTTS_EQUAL(*items[3], 40);
    RTTS_EQUAL(*items[4], 20);
};

