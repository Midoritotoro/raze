#include <tests/rts/rts.h>
#include <raze/algorithm/find/Count.h>
#include <raze/algorithm/find/CountIf.h>
#include <raze/algorithm/find/CountIfNot.h>
#include <raze/algorithm/numeric/InnerProduct.h>
#include <raze/algorithm/numeric/Reduce.h>
#include <raze/algorithm/numeric/TransformReduce.h>
#include <raze/concurrency/ThreadPool.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <deque>
#include <functional>
#include <list>
#include <numeric>
#include <vector>

namespace {

namespace opt = raze::options;

inline constexpr std::size_t test_sizes[] = {
    0, 1, 7, 63, 64, 129, 2048, 2049, 10000, 32769
};

struct asym_acc {
    long long sum = 0;

    asym_acc() = default;
    explicit asym_acc(long long s) : sum(s) {}
    explicit asym_acc(int x) : sum(x) {}
    bool operator==(const asym_acc&) const = default;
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

RTTS_CASE("raze::algorithm::count_if, count, and count_if_not parallel") {
    for (std::size_t n : test_sizes) {
        const auto vi = make_seq<int>(n, 4);
        auto pred = [](auto x) { return x > 10; };
        const auto exp_if = std::ranges::count_if(vi, [](int x) { return x > 10; });
        const auto exp_eq = std::ranges::count(vi, 0);
        const auto exp_not = static_cast<std::ptrdiff_t>(n) - exp_if;

        RTTS_EQUAL(raze::algorithm::count_if[opt::par][opt::grain_size<64>](vi, pred), exp_if);
        RTTS_EQUAL(raze::algorithm::count_if[opt::par][opt::fscalar][opt::grain_size<64>](vi, pred), exp_if);
        RTTS_EQUAL(raze::algorithm::count_if[opt::par][opt::fautovec][opt::grain_size<64>](vi, pred), exp_if);
        RTTS_EQUAL(raze::algorithm::count_if[opt::par][opt::grain_size<64>](vi, pred, [](auto x) { return x; }), exp_if);
        RTTS_EQUAL(raze::algorithm::count[opt::par][opt::grain_size<64>](vi, 0), exp_eq);
        RTTS_EQUAL(raze::algorithm::count_if_not[opt::par][opt::grain_size<64>](vi, pred), exp_not);

        auto a64 = make_aligned_seq<double, 64>(n, 4);
        const auto exp_d = std::ranges::count_if(a64, [](double x) { return x > 10.0; });
        RTTS_EQUAL(raze::algorithm::count_if[opt::par][opt::aligned<64>][opt::grain_size<64>](
            a64, [](auto x) { return x > 10.0; }), exp_d);
    }

    // uint8_t with > 300 matches exercises counter chunking in parallel chunks.
    std::vector<std::uint8_t> bytes(5000, 1);
    for (std::size_t i = 0; i < bytes.size(); i += 7) bytes[i] = 42;
    const auto exp_b = std::ranges::count(bytes, std::uint8_t{ 42 });
    RTTS_EXPECT(exp_b > 300);
    RTTS_EQUAL(raze::algorithm::count[opt::par][opt::grain_size<512>](bytes, std::uint8_t{ 42 }), exp_b);

    std::deque<int> dq(3000, 3);
    dq[100] = 7; dq[2500] = 7;
    RTTS_EQUAL(raze::algorithm::count[opt::par][opt::grain_size<64>](dq, 7), std::ptrdiff_t(2));

    std::list<int> lst{ 1, 2, 1, 3, 1 };
    RTTS_EQUAL(raze::algorithm::count[opt::par][opt::grain_size<2>](lst, 1), std::ptrdiff_t(3));
};

RTTS_CASE("raze::algorithm::reduce parallel") {
    for (std::size_t n : test_sizes) {
        const auto vi = make_seq<int>(n, 3);
        const int exp_sum = std::reduce(vi.begin(), vi.end(), 10, std::plus<>{});
        const int exp_xor = std::reduce(vi.begin(), vi.end(), 0x55, std::bit_xor<>{});
        const int exp_and = std::reduce(vi.begin(), vi.end(), ~0, std::bit_and<>{});
        const int exp_or  = std::reduce(vi.begin(), vi.end(), 0, std::bit_or<>{});

        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](vi, 10), exp_sum);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](vi, 0x55, std::bit_xor<>{}), exp_xor);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](vi, ~0, std::bit_and<>{}), exp_and);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](vi, 0, std::bit_or<>{}), exp_or);
        RTTS_EQUAL(raze::algorithm::reduce[opt::threads<1>](vi, 10), exp_sum);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::fscalar][opt::grain_size<64>](vi, 10), exp_sum);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::fstatic][opt::grain_size<64>](vi, 10), exp_sum);

        // Custom op (non-vectorizable).
        const int exp_max = n == 0 ? -1000 : (std::max)(-1000, *std::ranges::max_element(vi));
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](
            vi, -1000, [](int x, int y) { return x > y ? x : y; }), exp_max);

        // Aligned 64 and 128.
        auto a64 = make_aligned_seq<int, 64>(n, 3);
        auto a128 = make_aligned_seq<int, 128>(n, 3);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::aligned<64>][opt::grain_size<64>](a64, 10), exp_sum);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::aligned<128>][opt::grain_size<64>](a128, 10), exp_sum);

        // Asymmetric accumulator op(asym_acc, int) -> must fall back cleanly to sequential.
        const long long exp_ll = std::accumulate(vi.begin(), vi.end(), 5LL);
        const auto asym_res = raze::algorithm::reduce[opt::par][opt::grain_size<64>](
            vi, asym_acc(5LL), [](asym_acc acc, int x) { return asym_acc(acc.sum + x); });
        RTTS_EQUAL(asym_res.sum, exp_ll);
    }

    // multiplies on small array with 1s and 2s (no overflow).
    std::vector<int> mul_v(4096, 1);
    mul_v[10] = 2; mul_v[1000] = 3; mul_v[3000] = 5;
    RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](mul_v, 1, std::multiplies<>{}), 30);

    // Floating-point associative & strict.
    {
        std::vector<float> vf(10000);
        for (std::size_t i = 0; i < vf.size(); ++i)
            vf[i] = static_cast<float>((i % 13) + 1) * 0.25f;
        const float strict_exp = std::accumulate(vf.begin(), vf.end(), 0.0f);
        const float strict_got = raze::algorithm::reduce[opt::par][opt::strict][opt::grain_size<64>](vf, 0.0f);
        RTTS_EQUAL(strict_got, strict_exp);

        const float assoc_got = raze::algorithm::reduce[opt::par][opt::associative][opt::grain_size<64>](vf, 0.0f);
        RTTS_EXPECT(std::abs(assoc_got - strict_exp) < 1e-2f);
    }

    // std::array, std::deque, std::list.
    std::array<int, 256> arr{};
    arr.fill(2);
    RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<32>](arr), 512);

    std::deque<int> dq(3000, 1);
    RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](dq, 0), 3000);

    std::list<int> lst{ 1, 2, 3, 4 };
    RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<2>](lst, 0), 10);
};

RTTS_CASE("raze::algorithm::transform_reduce and inner_product parallel") {
    for (std::size_t n : test_sizes) {
        const auto a = make_seq<int>(n, 1);
        const auto b = make_seq<int>(n, 5);

        auto sq = [](auto x) { return x * x; };
        const int exp_u = std::transform_reduce(a.begin(), a.end(), 7, std::plus<>{}, [](int x) { return x * x; });
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](a, 7, std::plus<>{}, sq), exp_u);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::threads<1>](a, 7, std::plus<>{}, sq), exp_u);

        const int exp_dot = std::transform_reduce(a.begin(), a.end(), b.begin(), 3);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](a, b, 3), exp_dot);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](
            a.begin(), a.end(), b.begin(), 3), exp_dot);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](
            a, b, 3, std::plus<>{}, [](int x, int y) { return x - y; }),
            std::transform_reduce(a.begin(), a.end(), b.begin(), 3, std::plus<>{}, [](int x, int y) { return x - y; }));

        // Aligned 64 / (64,64) / (128,128).
        auto aa64 = make_aligned_seq<int, 64>(n, 1);
        auto ab64 = make_aligned_seq<int, 64>(n, 5);
        auto aa128 = make_aligned_seq<int, 128>(n, 1);
        auto ab128 = make_aligned_seq<int, 128>(n, 5);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::aligned<64>][opt::grain_size<64>](aa64, 7, std::plus<>{}, sq), exp_u);
        const int tr_a64 = raze::algorithm::transform_reduce[opt::par][opt::aligned<64, 64>][opt::grain_size<64>](aa64, ab64, 3);
        const int tr_a128 = raze::algorithm::transform_reduce[opt::par][opt::aligned<128, 128>][opt::grain_size<64>](aa128, ab128, 3);
        RTTS_EQUAL(tr_a64, exp_dot);
        RTTS_EQUAL(tr_a128, exp_dot);

        // inner_product[associative][par] and [strict][par].
        RTTS_EQUAL(raze::algorithm::inner_product[opt::associative][opt::par][opt::grain_size<64>](a, b, 3), exp_dot);
        RTTS_EQUAL(raze::algorithm::inner_product[opt::strict][opt::par][opt::grain_size<64>](a, b, 3), exp_dot);
    }

    // Unequal binary lengths.
    {
        const auto a = make_seq<int>(5000, 1);
        const auto b = make_seq<int>(3000, 2);
        const int exp = std::transform_reduce(a.begin(), a.begin() + 3000, b.begin(), 0);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](a, b, 0), exp);
    }

    // Floating-point strict vs associative.
    {
        std::vector<double> a(10000), b(10000);
        for (std::size_t i = 0; i < a.size(); ++i) {
            a[i] = static_cast<double>((i % 11) + 1) * 0.125;
            b[i] = static_cast<double>((i % 7) + 1) * 0.25;
        }
        const double strict_exp = std::inner_product(a.begin(), a.end(), b.begin(), 0.0);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::strict][opt::grain_size<64>](a, b, 0.0), strict_exp);
        RTTS_EQUAL(raze::algorithm::inner_product[opt::strict][opt::par][opt::grain_size<64>](a, b, 0.0), strict_exp);

        const double assoc_got = raze::algorithm::transform_reduce[opt::par][opt::associative][opt::grain_size<64>](a, b, 0.0);
        RTTS_EXPECT(std::abs(assoc_got - strict_exp) < 1e-6);
    }

    // std::deque & std::list.
    std::deque<int> dqa(3000, 2), dqb(3000, 3);
    RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](dqa, dqb, 0), 18000);
    std::list<int> la{ 1, 2, 3 }, lb{ 4, 5, 6 };
    RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<2>](la, lb, 0), 32);

    // Parallel extended ops: min, max, bit_xnor, logical_and, logical_or, lambda add, L2, Chebyshev.
    {
        namespace vx = raze::vx;
        const auto a = make_seq<int>(10000, 3);
        const auto b = make_seq<int>(10000, 11);
        std::vector<std::uint32_t> u(10000);
        for (std::size_t i = 0; i < u.size(); ++i) u[i] = static_cast<std::uint32_t>(i * 2654435761u + 7u);

        const int exp_add  = std::reduce(a.begin(), a.end(), 10, std::plus<>{});
        const int exp_min  = std::min(1000, *std::ranges::min_element(a));
        const int exp_max  = std::max(-1000, *std::ranges::max_element(a));
        const std::uint32_t exp_xnor = std::reduce(u.begin(), u.end(), ~0u,
            [](std::uint32_t x, std::uint32_t y) { return ~(x ^ y); });

        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](a, 10, [](auto x, auto y) { return x + y; }), exp_add);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](a, 1000, vx::vertical_min), exp_min);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](a, 1000, std::ranges::min), exp_min);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](a, -1000, vx::vertical_max), exp_max);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](u, ~0u, [](auto x, auto y) { return ~(x ^ y); }), exp_xnor);

        std::vector<int> nz(10000, 3), one_zero(10000, 2);
        one_zero[7777] = 0;
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](nz, 1, std::logical_and<>{}), 1);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](one_zero, 1, std::logical_and<>{}), 0);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](one_zero, 0, std::logical_or<>{}), 1);

        std::vector<int> zeros(10000, 0);
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](zeros, 0, std::logical_or<>{}), 0);
        zeros[8888] = 5;
        RTTS_EQUAL(raze::algorithm::reduce[opt::par][opt::grain_size<64>](zeros, 0, std::logical_or<>{}), 1);

        const int exp_l2 = std::transform_reduce(a.begin(), a.end(), b.begin(), 0, std::plus<>{},
            [](int x, int y) { int d = x - y; return d * d; });
        const int exp_cheb = std::transform_reduce(a.begin(), a.end(), b.begin(), 0,
            [](int x, int y) { return x > y ? x : y; },
            [](int x, int y) { return std::abs(x - y); });
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](
            a, b, 0, std::plus<>{}, [](auto x, auto y) { auto d = x - y; return d * d; }), exp_l2);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::par][opt::grain_size<64>](
            a, b, 0, vx::vertical_max, [](auto x, auto y) { return raze::math::abs(x - y); }), exp_cheb);
    }
};

