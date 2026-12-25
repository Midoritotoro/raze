#include <tests/rts/rts.h>
#include <raze/algorithm/find/KnuthMorrisPrattSearch.h>
#include <algorithm>
#include <list>
#include <ranges>
#include <string>
#include <vector>

RTTS_CASE("raze::algorithm::knuth_morris_pratt_search basic and worst-case") {
    const std::string hay(500, 'a');
    std::string hay_b = hay + 'b';
    std::string pat(40, 'a');
    pat.push_back('b');

    auto exp = std::ranges::search(hay_b, pat);
    auto got = raze::algorithm::knuth_morris_pratt_search(hay_b, pat);
    RTTS_EQUAL(got.begin() - hay_b.begin(), exp.begin() - hay_b.begin());
    RTTS_EQUAL(got.end() - hay_b.begin(), exp.end() - hay_b.begin());

    RTTS_EXPECT(raze::algorithm::knuth_morris_pratt_search(hay, pat).begin() == hay.end());
    RTTS_EXPECT(raze::algorithm::knuth_morris_pratt_search(hay, std::string("")).begin() == hay.begin());

    raze::algorithm::knuth_morris_pratt_searcher s(pat.begin(), pat.end());
    RTTS_EQUAL(s(hay_b.begin(), hay_b.end()).begin() - hay_b.begin(), exp.begin() - hay_b.begin());
};

RTTS_CASE("raze::algorithm::knuth_morris_pratt_search forward iterator") {
    std::list<int> hay{ 1, 2, 1, 2, 1, 2, 3, 4 };
    std::list<int> pat{ 1, 2, 3, 4 };
    auto r = raze::algorithm::knuth_morris_pratt_search(hay, pat);
    RTTS_EQUAL(std::distance(hay.begin(), r.begin()), 4);
    RTTS_EQUAL(std::distance(hay.begin(), r.end()), 8);
};

