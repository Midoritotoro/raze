#include <tests/rts/rts.h>
#include <raze/algorithm/partition/Gather.h>
#include <list>
#include <vector>

RTTS_CASE("raze::algorithm::gather stability and pivot positions") {
    const std::vector<rtts::test_item> base{
        { 0, 1 }, { 1, 2 }, { 0, 3 }, { 1, 4 }, { 1, 5 }, { 0, 6 }, { 1, 7 }, { 0, 8 }
    };
    auto is_one = [](const rtts::test_item& x) { return x.key == 1; };

    for (size_t p : { size_t(0), size_t(4), base.size() }) {
        auto v = base;
        auto r = raze::algorithm::gather(v, v.begin() + static_cast<ptrdiff_t>(p), is_one);
        RTTS_EQUAL(r.end() - r.begin(), 4);
        int last_id = 0;
        for (auto it = r.begin(); it != r.end(); ++it) {
            RTTS_EXPECT(is_one(*it));
            RTTS_EXPECT(it->payload > last_id);
            last_id = it->payload;
        }
        for (auto it = v.begin(); it != r.begin(); ++it) RTTS_EXPECT(!is_one(*it));
        for (auto it = r.end(); it != v.end(); ++it) RTTS_EXPECT(!is_one(*it));
    }

    // All / none matching
    std::vector<int> none{ 1, 3, 5, 7 };
    auto rn = raze::algorithm::gather(none, none.begin() + 2, [](int x) { return x % 2 == 0; });
    RTTS_EXPECT(rn.begin() == rn.end());

    std::list<int> lst{ 1, 2, 3, 4, 5, 6 };
    auto rl = raze::algorithm::gather(lst, std::next(lst.begin(), 3), [](int x) { return x % 2 == 0; });
    RTTS_EQUAL(std::distance(rl.begin(), rl.end()), 3);
    RTTS_EXPECT((lst == std::list<int>{ 1, 3, 2, 4, 6, 5 }));
};

