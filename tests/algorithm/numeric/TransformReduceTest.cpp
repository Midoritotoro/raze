#include <tests/rts/rts.h>
#include <raze/algorithm/numeric/TransformReduce.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <list>
#include <numeric>
#include <ranges>
#include <vector>
#include <random>

RTTS_CASE_TPL("raze::algorithm::transform_reduce", rtts::algorithm::all_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;

    for (size_t sz : { size_t(0), size_t(1), size_t(5), size_t(32), size_t(100) }) {
        std::vector<T> a(sz), b(sz);
        for (size_t i = 0; i < sz; ++i) {
            a[i] = static_cast<T>(i & 1);
            b[i] = static_cast<T>((i + 1) & 1);
        }

        auto sq = [](T x) { return static_cast<T>(x * x); };
        const T exp_u = std::transform_reduce(a.begin(), a.end(), T(2), std::plus<>{}, sq);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, T(2), std::plus<>{}, sq), exp_u);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fscalar](a.begin(), a.end(), T(2), std::plus<>{}, sq), exp_u);

        const T exp_b1 = std::transform_reduce(a.begin(), a.end(), b.begin(), T(3));
        const T exp_b2 = std::transform_reduce(a.begin(), a.end(), b.begin(), T(3), std::plus<>{}, std::plus<>{});
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, T(3)), exp_b1);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a.begin(), a.end(), b.begin(), T(3)), exp_b1);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fscalar](a, b, T(3), std::plus<>{}, std::plus<>{}), exp_b2);
    }

    static_assert([]() constexpr {
        std::array<T, 4> a{ T(1), T(2), T(3), T(4) };
        std::array<T, 4> b{ T(2), T(3), T(4), T(5) };
        return raze::algorithm::transform_reduce(a, b, T(0)) == T(40)
            && raze::algorithm::transform_reduce(a, T(0), std::plus<>{}, [](T x) constexpr { return static_cast<T>(x * T(2)); }) == T(20);
    }());
};

RTTS_CASE("raze::algorithm::transform_reduce single-pass input and non-common sentinel") {
    const std::vector<int> a{ 1, 2, 3, 4 };
    const std::vector<int> b{ 10, 20, 30, 40 };
    rtts::single_pass_input_range<int> sp1(a);
    rtts::single_pass_input_range<int> sp2(b);
    RTTS_EQUAL(raze::algorithm::transform_reduce(sp1, sp2, 0), 300);

    RTTS_EQUAL(raze::algorithm::transform_reduce(
        rtts::make_non_common(a), 0, std::plus<>{}, [](int x) { return x * x; }), 30);
};

namespace {
    inline constexpr unsigned fuzz_seeds[] = { 42u, 0x9E3779B9u, 0xDEADBEEFu };

    template <class T>
    void transform_reduce_fuzz(unsigned seed, size_t iters) {
        namespace opt = raze::options;
        std::mt19937 rng(seed);
        const size_t max_n = (sizeof(T) == 1) ? 25u : 256u;
        auto sq = [](T x) { return static_cast<T>(x * x); };

        for (size_t it = 0; it < iters; ++it) {
            const size_t n1 = static_cast<size_t>(rng() % (max_n + 1));
            const size_t n2 = (it % 3 == 0) ? n1 : static_cast<size_t>(rng() % (max_n + 1));
            const size_t len = (n1 < n2) ? n1 : n2;

            std::vector<T> a(n1), b(n2);
            for (size_t i = 0; i < n1; ++i) {
                if constexpr (sizeof(T) == 1) a[i] = static_cast<T>(rng() % 3u);
                else a[i] = static_cast<T>(static_cast<int>(rng() % 11u) - (std::is_signed_v<T> ? 5 : 0));
            }
            for (size_t i = 0; i < n2; ++i) {
                if constexpr (sizeof(T) == 1) b[i] = static_cast<T>(rng() % 3u);
                else b[i] = static_cast<T>(static_cast<int>(rng() % 11u) - (std::is_signed_v<T> ? 5 : 0));
            }

            const T init = static_cast<T>(rng() % 21u);

            const T exp_u = std::transform_reduce(a.begin(), a.end(), init, std::plus<>{}, sq);
            RTTS_EQUAL(raze::algorithm::transform_reduce(a, init, std::plus<>{}, sq), exp_u);
            RTTS_EQUAL(raze::algorithm::transform_reduce(a.begin(), a.end(), init, std::plus<>{}, sq), exp_u);
            RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fscalar](a, init, std::plus<>{}, sq), exp_u);
            RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fstatic](a, init, std::plus<>{}, sq), exp_u);

            const T exp_b1 = std::transform_reduce(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(len), b.begin(), init);
            const T exp_b2 = std::transform_reduce(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(len), b.begin(), init,
                                                   std::plus<>{}, std::plus<>{});
            RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, init), exp_b1);
            RTTS_EQUAL(raze::algorithm::transform_reduce(a.begin(), a.begin() + static_cast<std::ptrdiff_t>(len), b.begin(), init), exp_b1);
            RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fscalar](a, b, init, std::plus<>{}, std::plus<>{}), exp_b2);
            RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fstatic](a, b, init), exp_b1);

            if (it % 8 == 0 && n1 <= 64 && n2 <= 64) {
                std::list<T> la(a.begin(), a.end());
                std::list<T> lb(b.begin(), b.end());
                RTTS_EQUAL(raze::algorithm::transform_reduce(la, lb, init), exp_b1);
            }
        }
    }
}

RTTS_CASE_TPL("raze::algorithm::transform_reduce fuzz", rtts::algorithm::all_types)
<class T>(rtts::type<T>) {
    for (unsigned seed : fuzz_seeds)
        transform_reduce_fuzz<T>(seed, 40);
};

RTTS_CASE("raze::algorithm::transform_reduce extended ops and generalized binary") {
    namespace opt = raze::options;
    namespace vx = raze::vx;

    auto abs_diff = [](auto x, auto y) { return raze::math::abs(x - y); };
    auto sq_diff  = [](auto x, auto y) { auto d = x - y; return d * d; };
    auto xnor_op  = [](auto a, auto b) { return ~(a ^ b); };

    for (size_t sz : { size_t(0), size_t(1), size_t(7), size_t(31), size_t(64), size_t(137) }) {
        std::vector<int> a(sz), b(sz);
        std::vector<uint32_t> ua(sz);
        for (size_t i = 0; i < sz; ++i) {
            a[i] = static_cast<int>((i * 13 + 3) % 41) - 20;
            b[i] = static_cast<int>((i * 7 + 9) % 41) - 20;
            ua[i] = static_cast<uint32_t>(i * 1103515245u + 12345u);
        }

        // Binary L2 squared distance (plus + sq_diff)
        const int exp_l2 = std::transform_reduce(a.begin(), a.end(), b.begin(), 0, std::plus<>{},
            [](int x, int y) { int d = x - y; return d * d; });
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, 0, std::plus<>{}, sq_diff), exp_l2);
        RTTS_EQUAL(raze::algorithm::transform_reduce[opt::fscalar](a, b, 0, std::plus<>{}, sq_diff), exp_l2);

        // Binary Chebyshev distance (max + abs_diff)
        const int exp_cheb = std::transform_reduce(a.begin(), a.end(), b.begin(), 0,
            [](int x, int y) { return x > y ? x : y; },
            [](int x, int y) { return std::abs(x - y); });
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, 0, vx::vertical_max, abs_diff), exp_cheb);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, 0, std::ranges::max, abs_diff), exp_cheb);

        // Binary L1 distance (plus + abs_diff)
        const int exp_l1 = std::transform_reduce(a.begin(), a.end(), b.begin(), 0, std::plus<>{},
            [](int x, int y) { return std::abs(x - y); });
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, 0, std::plus<>{}, abs_diff), exp_l1);

        // Binary min + plus
        const int exp_min_sum = std::transform_reduce(a.begin(), a.end(), b.begin(), 1000,
            [](int x, int y) { return x < y ? x : y; }, std::plus<>{});
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, b, 1000, vx::vertical_min, std::plus<>{}), exp_min_sum);

        // Unary min, max, bit_xnor, logical_and, logical_or
        const int exp_umin = std::transform_reduce(a.begin(), a.end(), 1000,
            [](int x, int y) { return x < y ? x : y; }, [](int x) { return x * 2; });
        const int exp_umax = std::transform_reduce(a.begin(), a.end(), -1000,
            [](int x, int y) { return x > y ? x : y; }, [](int x) { return x * 2; });
        const uint32_t exp_uxnor = std::transform_reduce(ua.begin(), ua.end(), ~0u,
            [](uint32_t x, uint32_t y) { return ~(x ^ y); }, [](uint32_t x) { return x + 1u; });
        const int exp_ulor = std::transform_reduce(a.begin(), a.end(), 0, std::logical_or<>{},
            [](int x) { return x * x; });
        const int exp_uland = std::transform_reduce(a.begin(), a.end(), 1, std::logical_and<>{},
            [](int x) { return x + 100; });

        RTTS_EQUAL(raze::algorithm::transform_reduce(a, 1000, vx::vertical_min, [](auto x) { return x * 2; }), exp_umin);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, -1000, vx::vertical_max, [](auto x) { return x * 2; }), exp_umax);
        RTTS_EQUAL(raze::algorithm::transform_reduce(ua, ~0u, xnor_op, [](auto x) { return x + 1u; }), exp_uxnor);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, 0, std::logical_or<>{}, [](auto x) { return x * x; }), exp_ulor);
        RTTS_EQUAL(raze::algorithm::transform_reduce(a, 1, std::logical_and<>{}, [](auto x) { return x + 100; }), exp_uland);
    }

    // Floating-point associative Chebyshev & L2
    std::vector<float> fa(100), fb(100);
    for (size_t i = 0; i < fa.size(); ++i) {
        fa[i] = static_cast<float>(static_cast<int>(i % 19) - 9) * 0.5f;
        fb[i] = static_cast<float>(static_cast<int>((i * 3) % 19) - 9) * 0.25f;
    }
    const float exp_fcheb = std::transform_reduce(fa.begin(), fa.end(), fb.begin(), 0.0f,
        [](float x, float y) { return x > y ? x : y; },
        [](float x, float y) { return std::abs(x - y); });
    RTTS_EQUAL(raze::algorithm::transform_reduce[opt::associative](fa, fb, 0.0f, vx::vertical_max, abs_diff), exp_fcheb);
};
