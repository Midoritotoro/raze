#include <tests/rts/rts.h>
#include <raze/algorithm/find/OneOfEqual.h>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::one_of_equal", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n, T(1));
        RTTS_EXPECT(!raze::algorithm::one_of_equal(v, T(9)));
        RTTS_EXPECT(!raze::algorithm::one_of_equal[opt::fscalar](v, T(9)));
        if (n > 0) {
            auto m = v;
            m[n / 2] = T(9);
            RTTS_EXPECT(raze::algorithm::one_of_equal(m, T(9)));
            RTTS_EXPECT(raze::algorithm::one_of_equal(m.begin(), m.end(), T(9)));
            RTTS_EXPECT(raze::algorithm::one_of_equal[opt::fscalar](m, T(9)));
            RTTS_EXPECT(raze::algorithm::one_of_equal[opt::fstatic](m, T(9)));
            RTTS_EXPECT(raze::algorithm::one_of_equal[opt::unroll<2>](m, T(9)));
            if (n >= 2) {
                m[0] = T(9);
                RTTS_EXPECT(!raze::algorithm::one_of_equal(m, T(9)));
            }
        }
    }
    static_assert(raze::algorithm::one_of_equal(std::array<T, 4>{ T(1), T(9), T(2), T(3) }, T(9)));
    static_assert(!raze::algorithm::one_of_equal(std::array<T, 4>{ T(1), T(9), T(9), T(3) }, T(9)));
};

RTTS_CASE("raze::algorithm::one_of_equal list and projection") {
    std::list<rtts::test_item> lst{ { 1, 0 }, { 7, 1 }, { 2, 2 } };
    RTTS_EXPECT(raze::algorithm::one_of_equal(lst, 7, &rtts::test_item::key));
    lst.front().key = 7;
    RTTS_EXPECT(!raze::algorithm::one_of_equal(lst, 7, &rtts::test_item::key));
};

