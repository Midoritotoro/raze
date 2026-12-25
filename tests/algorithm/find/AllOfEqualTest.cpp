#include <tests/rts/rts.h>
#include <raze/algorithm/find/AllOfEqual.h>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::all_of_equal", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n, T(7));
        RTTS_EXPECT(raze::algorithm::all_of_equal(v, T(7)));
        RTTS_EXPECT(raze::algorithm::all_of_equal(v.begin(), v.end(), T(7)));
        RTTS_EXPECT(raze::algorithm::all_of_equal[opt::fscalar](v, T(7)));
        RTTS_EXPECT(raze::algorithm::all_of_equal[opt::fstatic](v, T(7)));
        RTTS_EXPECT(raze::algorithm::all_of_equal[opt::unroll<2>](v, T(7)));
        if (n > 0) {
            RTTS_EXPECT(!raze::algorithm::all_of_equal(v, T(8)));
            for (size_t pos : { size_t(0), n / 2, n - 1 }) {
                auto m = v;
                m[pos] = T(9);
                RTTS_EXPECT(!raze::algorithm::all_of_equal(m, T(7)));
                RTTS_EXPECT(!raze::algorithm::all_of_equal[opt::fscalar](m, T(7)));
            }
        } else {
            RTTS_EXPECT(raze::algorithm::all_of_equal(v, T(8)));
        }
    }
    static_assert(raze::algorithm::all_of_equal(std::array<T, 4>{ T(3), T(3), T(3), T(3) }, T(3)));
    static_assert(!raze::algorithm::all_of_equal(std::array<T, 4>{ T(3), T(2), T(3), T(3) }, T(3)));
};

RTTS_CASE("raze::algorithm::all_of_equal list and projection") {
    std::list<rtts::test_item> lst{ { 5, 1 }, { 5, 2 }, { 5, 3 } };
    RTTS_EXPECT(raze::algorithm::all_of_equal(lst, 5, &rtts::test_item::key));
    lst.back().key = 6;
    RTTS_EXPECT(!raze::algorithm::all_of_equal(lst, 5, &rtts::test_item::key));
};

