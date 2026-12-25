#include <tests/rts/rts.h>
#include <raze/algorithm/find/BoyerMooreHorspoolSearch.h>
#include <algorithm>
#include <ranges>
#include <string>
#include <vector>

RTTS_CASE("raze::algorithm::boyer_moore_horspool_search byte LUT") {
    const std::string hay = "abacaabadcabacabaabbababacacab";
    for (const std::string pat : { std::string(""), std::string("a"), std::string("abacab"), std::string("baabb"), std::string("cab"), std::string("zzzz"), hay, hay + "x" }) {
        auto exp = std::ranges::search(hay, pat);
        auto got = raze::algorithm::boyer_moore_horspool_search(hay, pat);
        RTTS_EQUAL(got.begin() - hay.begin(), exp.begin() - hay.begin());
        RTTS_EQUAL(got.end() - hay.begin(), exp.end() - hay.begin());

        raze::algorithm::boyer_moore_horspool_searcher s(pat.begin(), pat.end());
        auto got2 = s(hay.begin(), hay.end());
        RTTS_EQUAL(got2.begin() - hay.begin(), exp.begin() - hay.begin());
    }
};

RTTS_CASE("raze::algorithm::boyer_moore_horspool_search int hash map and custom pred") {
    const std::vector<int> hay{ 1, 2, 1, 2, 3, 1, 2, 3, 4, 5, 1, 2 };
    const std::vector<int> pat{ 1, 2, 3, 4 };
    const std::vector<int> miss{ 9, 9, 9 };
    auto r = raze::algorithm::boyer_moore_horspool_search(hay, pat);
    RTTS_EQUAL(r.begin() - hay.begin(), 5);
    RTTS_EQUAL(r.end() - hay.begin(), 9);
    RTTS_EXPECT(raze::algorithm::boyer_moore_horspool_search(hay, miss).begin() == hay.end());

    auto eq_mod = [](int a, int b) { return (a % 10) == (b % 10); };
    std::vector<int> pat_mod{ 11, 12, 13, 14 };
    auto rm = raze::algorithm::boyer_moore_horspool_search(hay, pat_mod, eq_mod);
    RTTS_EQUAL(rm.begin() - hay.begin(), 5);
};

