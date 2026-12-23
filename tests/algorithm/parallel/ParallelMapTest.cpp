#include <tests/rts/rts.h>
#include <raze/algorithm/batch/ForEach.h>
#include <raze/algorithm/batch/ForEachN.h>
#include <raze/algorithm/fill/Fill.h>
#include <raze/algorithm/fill/FillN.h>
#include <raze/algorithm/replace/Replace.h>
#include <raze/algorithm/replace/ReplaceIf.h>
#include <raze/concurrency/ThreadPool.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <deque>
#include <list>
#include <numeric>
#include <string>
#include <vector>

namespace {

namespace opt = raze::options;

inline constexpr std::size_t test_sizes[] = {
    0, 1, 7, 63, 64, 129, 2048, 2049, 10000, 32769
};

template <class T, std::size_t Align>
rtts::aligned_buffer<T, Align> make_aligned_seq(std::size_t n, int seed_offset = 0) {
    rtts::aligned_buffer<T, Align> buf(n);
    for (std::size_t i = 0; i < n; ++i)
        buf[i] = static_cast<T>(static_cast<int>((i * 7 + seed_offset) % 101) - 50);
    return buf;
}

template <class T>
std::vector<T> make_seq(std::size_t n, int seed_offset = 0) {
    std::vector<T> v(n);
    for (std::size_t i = 0; i < n; ++i)
        v[i] = static_cast<T>(static_cast<int>((i * 7 + seed_offset) % 101) - 50);
    return v;
}

} // namespace

RTTS_CASE("raze::algorithm::for_each and for_each_n parallel") {
    raze::concurrency::thread_pool custom_pool(3);
    raze::concurrency::thread_pool single_pool(1);

    auto simd_add1 = [](auto& x) { x += 1; };
    auto scalar_add = [](int& x) { x = x * 2 + 1; };

    for (std::size_t n : test_sizes) {
        const auto base = make_seq<int>(n, 3);
        auto exp_simd = base;
        for (auto& x : exp_simd) x += 1;
        auto exp_scalar = base;
        for (auto& x : exp_scalar) x = x * 2 + 1;

        auto check = [&](auto algo, auto fn, const std::vector<int>& exp) {
            auto v = base;
            auto res = algo(v, fn);
            RTTS_EXPECT(res.in == v.end());
            RTTS_ALL_EQUAL(v, exp);
        };

        check(raze::algorithm::for_each[opt::par], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads<1>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads<2>][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads<4>][opt::grain_size(128)], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads(0)][opt::grain_size(0)], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads(1)], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::threads(3)][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::pool(custom_pool)][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::pool(single_pool)][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::fscalar][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::fautovec][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::fstatic][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::unroll<1>][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::unroll<2>][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::compact][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::max_width<128>][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::max_width<256>][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::small][opt::grain_size<64>], simd_add1, exp_simd);
        check(raze::algorithm::for_each[opt::par][opt::grain_size<64>], scalar_add, exp_scalar);

        // for_each_n
        auto vn = base;
        const auto res_n = raze::algorithm::for_each_n[opt::par][opt::grain_size<64>](
            vn.begin(), static_cast<std::ptrdiff_t>(n), simd_add1);
        RTTS_EXPECT(res_n.in == vn.end());
        RTTS_ALL_EQUAL(vn, exp_simd);

        // Aligned 32 / 64 / 128
        auto a32 = make_aligned_seq<int, 32>(n, 3);
        raze::algorithm::for_each[opt::par][opt::grain_size<64>][opt::aligned<32>](a32, simd_add1);
        RTTS_ALL_EQUAL(a32, exp_simd);

        auto a64 = make_aligned_seq<int, 64>(n, 3);
        raze::algorithm::for_each[opt::par][opt::grain_size<64>][opt::aligned<64>](a64, simd_add1);
        RTTS_ALL_EQUAL(a64, exp_simd);

        auto a128 = make_aligned_seq<int, 128>(n, 3);
        raze::algorithm::for_each[opt::par][opt::grain_size<64>][opt::aligned<128>](a128, simd_add1);
        RTTS_ALL_EQUAL(a128, exp_simd);

        // Projection
        auto vp = base;
        raze::algorithm::for_each[opt::par][opt::grain_size<64>](vp, simd_add1, [](auto& x) -> auto& { return x; });
        RTTS_ALL_EQUAL(vp, exp_simd);

        // Const range
        const auto& cbase = base;
        raze::algorithm::for_each[opt::par][opt::grain_size<64>](cbase, [](const int&) {});
    }

    // std::array (static_size), std::deque, std::list fallback.
    std::array<int, 512> arr{};
    std::iota(arr.begin(), arr.end(), 0);
    raze::algorithm::for_each[opt::par][opt::grain_size<32>](arr, simd_add1);
    RTTS_EQUAL(arr[0], 1);
    RTTS_EQUAL(arr[511], 512);

    std::deque<int> dq(4096, 10);
    raze::algorithm::for_each[opt::par][opt::grain_size<64>](dq, simd_add1);
    RTTS_EQUAL(dq.front(), 11);
    RTTS_EQUAL(dq.back(), 11);

    std::list<int> lst(64, 5);
    raze::algorithm::for_each[opt::par][opt::grain_size<8>](lst, simd_add1);
    RTTS_EQUAL(lst.front(), 6);
    RTTS_EQUAL(lst.back(), 6);

    static_assert([]() constexpr {
        std::array<int, 8> a{ 1, 2, 3, 4, 5, 6, 7, 8 };
        raze::algorithm::for_each[opt::par](a, [](int& x) constexpr { x += 1; });
        return a[0] == 2 && a[7] == 9;
    }());
};

RTTS_CASE("raze::algorithm::fill and fill_n parallel") {
    raze::concurrency::thread_pool pool(3);

    for (std::size_t n : test_sizes) {
        // uint8_t native memset + no_native.
        std::vector<std::uint8_t> b1(n, 0), b2(n, 0), b3(n, 0);
        raze::algorithm::fill[opt::par][opt::grain_size<64>](b1, std::uint8_t{ 0x5A });
        raze::algorithm::fill[opt::par][opt::no_native][opt::grain_size<64>](b2, std::uint8_t{ 0x5A });
        raze::algorithm::fill_n[opt::pool(pool)][opt::grain_size<64>](b3.begin(), static_cast<std::ptrdiff_t>(n), std::uint8_t{ 0x5A });
        std::vector<std::uint8_t> bexp(n, 0x5A);
        RTTS_ALL_EQUAL(b1, bexp);
        RTTS_ALL_EQUAL(b2, bexp);
        RTTS_ALL_EQUAL(b3, bexp);

        // int SIMD + aliasing fill(v, v[0]).
        std::vector<int> vi(n, 0);
        raze::algorithm::fill[opt::par][opt::grain_size<64>](vi, 42);
        RTTS_ALL_EQUAL(vi, std::vector<int>(n, 42));

        if (n > 0) {
            auto alias_v = make_seq<int>(n, 5);
            const int first_val = alias_v[0];
            raze::algorithm::fill[opt::par][opt::grain_size<64>](alias_v, alias_v[0]);
            RTTS_ALL_EQUAL(alias_v, std::vector<int>(n, first_val));
        }

        // double aligned<64> / aligned<128>
        rtts::aligned_buffer<double, 64> ad64(n);
        raze::algorithm::fill[opt::par][opt::aligned<64>][opt::grain_size<64>](ad64, 3.25);
        for (std::size_t i = 0; i < n; ++i) RTTS_EQUAL(ad64[i], 3.25);

        rtts::aligned_buffer<double, 128> ad128(n);
        raze::algorithm::fill[opt::par][opt::aligned<128>][opt::grain_size<64>](ad128, -1.5);
        for (std::size_t i = 0; i < n; ++i) RTTS_EQUAL(ad128[i], -1.5);

        // std::string non-trivial copy
        if (n <= 2049) {
            std::vector<std::string> vs(n);
            raze::algorithm::fill[opt::par][opt::grain_size<64>](vs, std::string("hello_parallel"));
            for (const auto& s : vs) RTTS_EQUAL(s, std::string("hello_parallel"));
        }
    }

    // std::vector<bool>, std::deque, std::array
    std::vector<bool> vb(3000, false);
    raze::algorithm::fill[opt::par][opt::grain_size<64>](vb, true);
    RTTS_EXPECT(std::ranges::all_of(vb, [](bool b) { return b; }));

    std::deque<int> dq(3000, 0);
    raze::algorithm::fill[opt::par][opt::grain_size<64>](dq, 99);
    RTTS_EQUAL(dq.front(), 99);
    RTTS_EQUAL(dq.back(), 99);

    std::array<int, 256> arr{};
    raze::algorithm::fill[opt::par][opt::grain_size<32>](arr, 7);
    RTTS_EQUAL(arr[0], 7);
    RTTS_EQUAL(arr[255], 7);

    static_assert([]() constexpr {
        std::array<int, 8> a{};
        raze::algorithm::fill[opt::par](a, 3);
        return a[0] == 3 && a[7] == 3;
    }());
};

RTTS_CASE("raze::algorithm::replace_if and replace parallel") {
    for (std::size_t n : test_sizes) {
        const auto base = make_seq<int>(n, 2);
        auto exp_neg = base;
        std::ranges::replace_if(exp_neg, [](int x) { return x < 0; }, 0);
        auto exp_eq = base;
        std::ranges::replace(exp_eq, 0, 999);

        auto v1 = base, v2 = base, v3 = base, v4 = base;
        raze::algorithm::replace_if[opt::par][opt::grain_size<64>](v1, [](auto x) { return x < 0; }, 0);
        raze::algorithm::replace_if[opt::par][opt::dense][opt::grain_size<64>](v2, [](auto x) { return x < 0; }, 0);
        raze::algorithm::replace_if[opt::par][opt::sparse][opt::grain_size<64>](v3, [](auto x) { return x < 0; }, 0);
        raze::algorithm::replace[opt::par][opt::grain_size<64>](v4, 0, 999);
        RTTS_ALL_EQUAL(v1, exp_neg);
        RTTS_ALL_EQUAL(v2, exp_neg);
        RTTS_ALL_EQUAL(v3, exp_neg);
        RTTS_ALL_EQUAL(v4, exp_eq);

        // Aligned 64 / 128 + projection
        auto a64 = make_aligned_seq<int, 64>(n, 2);
        raze::algorithm::replace_if[opt::par][opt::aligned<64>][opt::grain_size<64>](
            a64, [](auto x) { return x < 0; }, 0, [](auto x) { return x; });
        RTTS_ALL_EQUAL(a64, exp_neg);

        auto a128 = make_aligned_seq<int, 128>(n, 2);
        raze::algorithm::replace[opt::par][opt::aligned<128>][opt::grain_size<64>](a128, 0, 999);
        RTTS_ALL_EQUAL(a128, exp_eq);

        // Aliasing replace(v, v[0], v[1]) for int
        if (n >= 2) {
            auto av = base;
            auto aexp = base;
            const int old_v = av[0], new_v = av[1];
            std::ranges::replace(aexp, old_v, new_v);
            raze::algorithm::replace[opt::par][opt::grain_size<64>](av, av[0], av[1]);
            RTTS_ALL_EQUAL(av, aexp);
        }
    }

    // Aliasing replace(v, v[0], v[1]) for std::string (!by_value).
    {
        std::vector<std::string> vs(3000);
        for (std::size_t i = 0; i < vs.size(); ++i)
            vs[i] = (i % 5 == 0) ? "alpha" : "beta";
        auto exp = vs;
        std::ranges::replace(exp, std::string("alpha"), std::string("beta"));
        raze::algorithm::replace[opt::par][opt::grain_size<64>](vs, vs[0], vs[1]);
        RTTS_ALL_EQUAL(vs, exp);
    }

    std::deque<int> dq(3000, 1);
    dq[1500] = 2;
    raze::algorithm::replace[opt::par][opt::grain_size<64>](dq, 1, 9);
    RTTS_EQUAL(dq[0], 9);
    RTTS_EQUAL(dq[1500], 2);
    RTTS_EQUAL(dq[2999], 9);
};

RTTS_CASE("raze::algorithm nested parallel execution") {
    raze::concurrency::thread_pool pool(4);
    constexpr std::size_t outer = 32;
    constexpr std::size_t inner = 512;

    std::vector<int> row_sums(outer, 0);
    std::vector<std::size_t> indices(outer);
    std::iota(indices.begin(), indices.end(), 0);

    raze::algorithm::for_each[opt::pool(pool)][opt::grain_size<1>](indices, [&](std::size_t r) {
        std::vector<int> buf(inner, static_cast<int>(r + 1));
        raze::algorithm::for_each[opt::pool(pool)][opt::grain_size<64>](buf, [](auto& x) { x *= 2; });
        int s = 0;
        for (int x : buf) s += x;
        row_sums[r] = s;
    });

    for (std::size_t r = 0; r < outer; ++r)
        RTTS_EQUAL(row_sums[r], static_cast<int>((r + 1) * 2 * inner));
};

