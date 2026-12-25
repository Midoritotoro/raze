#include <tests/rts/rts.h>
#include <raze/algorithm/find/OneOf.h>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::one_of", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    auto pred = [](auto x) { return x > T(5); };
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n, T(1));
        RTTS_EXPECT(!raze::algorithm::one_of(v, pred));
        RTTS_EXPECT(!raze::algorithm::one_of[opt::fscalar](v, pred));
        RTTS_EXPECT(!raze::algorithm::one_of[opt::fstatic](v, pred));
        RTTS_EXPECT(!raze::algorithm::one_of[opt::unroll<2>](v, pred));
        if (n > 0) {
            auto m = v;
            m[n / 2] = T(9);
            RTTS_EXPECT(raze::algorithm::one_of(m, pred));
            RTTS_EXPECT(raze::algorithm::one_of(m.begin(), m.end(), pred));
            RTTS_EXPECT(raze::algorithm::one_of[opt::fscalar](m, pred));
            if (n >= 2) {
                m[0] = T(9);
                RTTS_EXPECT(!raze::algorithm::one_of(m, pred));
                RTTS_EXPECT(!raze::algorithm::one_of[opt::fscalar](m, pred));
            }
        }
    }
    static_assert(raze::algorithm::one_of(std::array<T, 4>{ T(1), T(9), T(2), T(3) }, pred));
    static_assert(!raze::algorithm::one_of(std::array<T, 4>{ T(1), T(9), T(9), T(3) }, pred));
};

RTTS_CASE("raze::algorithm::one_of list and projection") {
    std::list<rtts::test_item> lst{ { 1, 0 }, { 7, 1 }, { 2, 2 } };
    RTTS_EXPECT(raze::algorithm::one_of(lst, [](int k) { return k > 5; }, &rtts::test_item::key));
    lst.back().key = 8;
    RTTS_EXPECT(!raze::algorithm::one_of(lst, [](int k) { return k > 5; }, &rtts::test_item::key));
};

