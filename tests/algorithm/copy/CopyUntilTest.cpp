#include <tests/rts/rts.h>
#include <raze/algorithm/copy/CopyUntil.h>
#include <algorithm>
#include <array>
#include <iterator>
#include <list>
#include <sstream>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::copy_until", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    auto pred = [](auto x) { return x >= T(10); };
    for (size_t n : { size_t(0), size_t(1), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(64), size_t(65), size_t(129) }) {
        std::vector<T> src(n), d1(n), d2(n);
        for (size_t i = 0; i < n; ++i) src[i] = static_cast<T>(i % 20);
        const ptrdiff_t exp = static_cast<ptrdiff_t>(std::min<size_t>(n, 10));
        auto r1 = raze::algorithm::copy_until(src, d1.begin(), pred);
        auto r2 = raze::algorithm::copy_until[opt::fscalar](src.begin(), src.end(), d2.begin(), pred);
        RTTS_EQUAL(r1.in - src.begin(), exp);
        RTTS_EQUAL(r1.out - d1.begin(), exp);
        RTTS_EQUAL(r2.in - src.begin(), exp);
        RTTS_EQUAL(r2.out - d2.begin(), exp);
        RTTS_EXPECT(std::equal(d1.begin(), r1.out, src.begin()));
        RTTS_EXPECT(std::equal(d2.begin(), r2.out, src.begin()));
    }
    static_assert([]() constexpr {
        std::array<T, 5> s{ T(1), T(2), T(15), T(3), T(4) }, d{};
        auto r = raze::algorithm::copy_until(s, d.begin(), [](auto x) { return x >= T(10); });
        return (r.out - d.begin()) == 2 && d[0] == T(1) && d[1] == T(2);
    }());
};

RTTS_CASE("raze::algorithm::copy_until list and input_iterator") {
    std::list<int> lst{ 1, 2, 3, 20, 4 };
    std::vector<int> out;
    raze::algorithm::copy_until(lst, std::back_inserter(out), [](int x) { return x >= 10; });
    RTTS_ALL_EQUAL(out, (std::vector<int>{ 1, 2, 3 }));

    std::istringstream iss("1 2 3 20 4");
    std::vector<int> out2;
    raze::algorithm::copy_until(std::istream_iterator<int>(iss), std::istream_iterator<int>{},
        std::back_inserter(out2), [](int x) { return x >= 10; });
    RTTS_ALL_EQUAL(out2, (std::vector<int>{ 1, 2, 3 }));
};

