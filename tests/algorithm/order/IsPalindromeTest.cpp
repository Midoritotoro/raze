#include <tests/rts/rts.h>
#include <raze/algorithm/order/IsPalindrome.h>
#include <algorithm>
#include <array>
#include <list>
#include <vector>

namespace {
    using test_types = rtts::types<int8_t, uint16_t, int32_t, uint64_t, float, double>;
}

RTTS_CASE_TPL("raze::algorithm::is_palindrome", test_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;
    for (size_t n : { size_t(0), size_t(1), size_t(2), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(129), size_t(257) }) {
        std::vector<T> v(n);
        for (size_t i = 0; i < n; ++i) v[i] = static_cast<T>(std::min(i, n - 1 - i) % 100);
        RTTS_EXPECT(raze::algorithm::is_palindrome(v));
        RTTS_EXPECT(raze::algorithm::is_palindrome(v.begin(), v.end()));
        RTTS_EXPECT(raze::algorithm::is_palindrome(v.data(), v.data() + n));
        RTTS_EXPECT(raze::algorithm::is_palindrome[opt::fscalar](v));
        RTTS_EXPECT(raze::algorithm::is_palindrome[opt::fstatic](v));
        RTTS_EXPECT(raze::algorithm::is_palindrome[opt::unroll<2>](v));
        if (n >= 2) {
            for (size_t pos : { size_t(0), n / 2 - 1, n - 1 }) {
                auto m = v;
                m[pos] = static_cast<T>(120);
                RTTS_EXPECT(!raze::algorithm::is_palindrome(m));
                RTTS_EXPECT(!raze::algorithm::is_palindrome[opt::fscalar](m));
            }
        }
    }
    static_assert(raze::algorithm::is_palindrome(std::array<T, 5>{ T(1), T(2), T(3), T(2), T(1) }));
    static_assert(!raze::algorithm::is_palindrome(std::array<T, 5>{ T(1), T(2), T(3), T(4), T(1) }));
};

RTTS_CASE("raze::algorithm::is_palindrome list, custom pred, and proj") {
    std::list<rtts::test_item> lst{ { 1, 0 }, { 2, 1 }, { 3, 2 }, { 2, 3 }, { 1, 4 } };
    RTTS_EXPECT(raze::algorithm::is_palindrome(lst, std::equal_to<>{}, &rtts::test_item::key));
    lst.back().key = 9;
    RTTS_EXPECT(!raze::algorithm::is_palindrome(lst, std::equal_to<>{}, &rtts::test_item::key));
};

