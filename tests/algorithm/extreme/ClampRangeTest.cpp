#include <tests/rts/rts.h>
#include <raze/algorithm/extreme/ClampRange.h>
#include <algorithm>
#include <array>
#include <cmath>
#include <functional>
#include <limits>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::clamp_range", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    const T lo = T(5);
    const T hi = T(15);
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> src(n), dst1(n), dst2(n), exp(n);
        for (size_t i = 0; i < n; ++i) {
            src[i] = static_cast<T>(i % 25);
            exp[i] = std::clamp(src[i], lo, hi);
        }
        auto r1 = raze::algorithm::clamp_range(src, dst1.begin(), lo, hi);
        auto r2 = raze::algorithm::clamp_range[opt::fscalar](src.begin(), src.end(), dst2.begin(), lo, hi);
        RTTS_EXPECT(r1.in == src.end() && r1.out == dst1.end());
        RTTS_EXPECT(r2.in == src.end() && r2.out == dst2.end());
        RTTS_ALL_EQUAL(dst1, exp);
        RTTS_ALL_EQUAL(dst2, exp);

        // In-place
        auto ip = src;
        raze::algorithm::clamp_range(ip, ip.begin(), lo, hi);
        RTTS_ALL_EQUAL(ip, exp);
    }
    static_assert([]() constexpr {
        std::array<T, 4> s{ T(1), T(5), T(10), T(20) }, d{};
        raze::algorithm::clamp_range(s, d.begin(), T(5), T(15));
        return d == std::array<T, 4>{ T(5), T(5), T(10), T(15) };
    }());
};

RTTS_CASE("raze::algorithm::clamp_range custom comp, proj, list, and NaN") {
    std::vector<rtts::test_item> items{ { 1, 0 }, { 10, 1 }, { 30, 2 } };
    std::vector<rtts::test_item> out(3);
    rtts::test_item lo{ 5, 99 }, hi{ 20, 98 };
    raze::algorithm::clamp_range(items, out.begin(), lo, hi, std::less<>{}, &rtts::test_item::key);
    RTTS_EQUAL(out[0].payload, 99);
    RTTS_EQUAL(out[1].payload, 1);
    RTTS_EQUAL(out[2].payload, 98);

    double nan = std::numeric_limits<double>::quiet_NaN();
    std::vector<double> vf(32, 10.0), vo(32, 0.0);
    vf[5] = nan;
    raze::algorithm::clamp_range(vf, vo.begin(), 0.0, 20.0);
    RTTS_EXPECT(std::isnan(vo[5]));
};

