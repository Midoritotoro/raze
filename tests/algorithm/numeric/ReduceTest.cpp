#include <tests/rts/rts.h>
#include <raze/algorithm/numeric/Reduce.h>
#include <raze/vx/Algorithm.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <limits>
#include <list>
#include <numeric>
#include <ranges>
#include <vector>
#include <random>

RTTS_CASE_TPL("raze::algorithm::reduce", rtts::algorithm::all_types)
<class T>(rtts::type<T>) {
    namespace opt = raze::options;

    for (size_t sz : { size_t(0), size_t(1), size_t(5), size_t(32), size_t(128) }) {
        std::vector<T> v(sz);
        for (size_t i = 0; i < sz; ++i)
            v[i] = static_cast<T>(i & 1);

        const T exp0 = std::reduce(v.begin(), v.end());
        const T exp5 = std::reduce(v.begin(), v.end(), T(5));

        RTTS_EQUAL(raze::algorithm::reduce(v), exp0);
        RTTS_EQUAL(raze::algorithm::reduce(v.begin(), v.end()), exp0);
        RTTS_EQUAL(raze::algorithm::reduce(v, T(5)), exp5);
        RTTS_EQUAL(raze::algorithm::reduce[opt::fscalar](v, T(5)), exp5);
        RTTS_EQUAL(raze::algorithm::reduce[opt::fstatic](v, T(5), std::plus<>{}), exp5);
    }

    static_assert([]() constexpr {
        std::array<T, 4> a{ T(1), T(2), T(3), T(4) };
        std::array<T, 0> e{};
        return raze::algorithm::reduce(a) == T(10)
            && raze::algorithm::reduce(e) == T(0)
            && raze::algorithm::reduce(a, T(1), std::multiplies<>{}) == T(24);
    }());
};

RTTS_CASE("raze::algorithm::reduce single-pass input and non-common sentinel") {
    const std::vector<int> v{ 2, 3, 5, 7 };
    rtts::single_pass_input_range<int> sp(v);
    RTTS_EQUAL(raze::algorithm::reduce(sp, 1, std::multiplies<>{}), 210);
    RTTS_EQUAL(raze::algorithm::reduce(rtts::make_non_common(v)), 17);
};

namespace {
    inline constexpr unsigned fuzz_seeds[] = { 42u, 0x9E3779B9u, 0xDEADBEEFu };

    template <class T>
    void reduce_fuzz(unsigned seed, size_t iters) {
        namespace opt = raze::options;
        std::mt19937 rng(seed);
        const size_t max_n = (sizeof(T) == 1) ? 40u : 256u;

        for (size_t it = 0; it < iters; ++it) {
            const size_t n = static_cast<size_t>(rng() % (max_n + 1));
            std::vector<T> v(n);
            for (size_t i = 0; i < n; ++i) {
                if constexpr (sizeof(T) == 1)
                    v[i] = static_cast<T>(rng() % 3u);
                else
                    v[i] = static_cast<T>(static_cast<int>(rng() % 21u) - (std::is_signed_v<T> ? 10 : 0));
            }

            const size_t lo = n ? static_cast<size_t>(rng() % (n + 1)) : 0;
            const size_t hi = n ? (lo + static_cast<size_t>(rng() % (n - lo + 1))) : 0;
            auto sub = std::ranges::subrange(v.begin() + static_cast<std::ptrdiff_t>(lo),
                                             v.begin() + static_cast<std::ptrdiff_t>(hi));
            const T init = static_cast<T>(rng() % 21u);

            const T exp0 = std::reduce(sub.begin(), sub.end());
            const T expi = std::reduce(sub.begin(), sub.end(), init);

            RTTS_EQUAL(raze::algorithm::reduce(sub), exp0);
            RTTS_EQUAL(raze::algorithm::reduce(sub.begin(), sub.end()), exp0);
            RTTS_EQUAL(raze::algorithm::reduce(sub, init), expi);
            RTTS_EQUAL(raze::algorithm::reduce[opt::fscalar](sub, init), expi);
            RTTS_EQUAL(raze::algorithm::reduce[opt::fstatic](sub, init, std::plus<>{}), expi);

            if (it % 8 == 0 && (hi - lo) <= 64) {
                std::list<T> lst(sub.begin(), sub.end());
                RTTS_EQUAL(raze::algorithm::reduce(lst, init), expi);
            }
        }
    }
}

RTTS_CASE_TPL("raze::algorithm::reduce fuzz", rtts::algorithm::all_types)
<class T>(rtts::type<T>) {
    for (unsigned seed : fuzz_seeds)
        reduce_fuzz<T>(seed, 40);
};

RTTS_CASE("raze::algorithm::reduce extended ops and AST callables") {
    namespace opt = raze::options;
    namespace vx = raze::vx;

    auto xnor_op = [](auto a, auto b) { return ~(a ^ b); };
    auto land_op = [](auto a, auto b) { return a && b; };
    auto lor_op  = [](auto a, auto b) { return a || b; };
    auto add_op  = [](auto a, auto b) { return a + b; };
    auto mul_op  = [](auto a, auto b) { return a * b; };

    for (size_t sz : { size_t(0), size_t(1), size_t(7), size_t(31), size_t(64), size_t(137) }) {
        std::vector<int> vi(sz);
        std::vector<uint32_t> vu(sz);
        for (size_t i = 0; i < sz; ++i) {
            vi[i] = static_cast<int>((i * 17 + 5) % 97) - 48;
            vu[i] = static_cast<uint32_t>(i * 2654435761u + 13u);
        }

        const int exp_add  = std::reduce(vi.begin(), vi.end(), 11, std::plus<>{});
        const int exp_min  = sz ? std::min(-5, *std::ranges::min_element(vi)) : -5;
        const int exp_max  = sz ? std::max(-100, *std::ranges::max_element(vi)) : -100;
        const uint32_t exp_xnor = std::reduce(vu.begin(), vu.end(), 0xA5A5A5A5u,
            [](uint32_t a, uint32_t b) { return ~(a ^ b); });

        RTTS_EQUAL(raze::algorithm::reduce(vi, 11, add_op), exp_add);
        RTTS_EQUAL(raze::algorithm::reduce(vi, -5, vx::vertical_min), exp_min);
        RTTS_EQUAL(raze::algorithm::reduce(vi, -5, std::ranges::min), exp_min);
        RTTS_EQUAL(raze::algorithm::reduce(vi, -100, vx::vertical_max), exp_max);
        RTTS_EQUAL(raze::algorithm::reduce(vi, -100, std::ranges::max), exp_max);
        RTTS_EQUAL(raze::algorithm::reduce(vu, 0xA5A5A5A5u, xnor_op), exp_xnor);
        RTTS_EQUAL(raze::algorithm::reduce[opt::fscalar](vu, 0xA5A5A5A5u, xnor_op), exp_xnor);

        // logical_and / logical_or with all-nonzero, containing-zero, and all-zero inputs.
        std::vector<int> nz(sz, 3), has_zero(sz, 2), all_zero(sz, 0);
        if (sz > 0) has_zero[sz / 2] = 0;

        auto ref_land = [](const std::vector<int>& v, int init) {
            return std::reduce(v.begin(), v.end(), init, std::logical_and<>{});
        };
        auto ref_lor = [](const std::vector<int>& v, int init) {
            return std::reduce(v.begin(), v.end(), init, std::logical_or<>{});
        };

        for (int init : { 0, 1, 5 }) {
            RTTS_EQUAL(raze::algorithm::reduce(nz, init, std::logical_and<>{}), ref_land(nz, init));
            RTTS_EQUAL(raze::algorithm::reduce(has_zero, init, std::logical_and<>{}), ref_land(has_zero, init));
            RTTS_EQUAL(raze::algorithm::reduce(all_zero, init, std::logical_and<>{}), ref_land(all_zero, init));
            RTTS_EQUAL(raze::algorithm::reduce(nz, init, land_op), ref_land(nz, init));
            RTTS_EQUAL(raze::algorithm::reduce(has_zero, init, land_op), ref_land(has_zero, init));

            RTTS_EQUAL(raze::algorithm::reduce(nz, init, std::logical_or<>{}), ref_lor(nz, init));
            RTTS_EQUAL(raze::algorithm::reduce(has_zero, init, std::logical_or<>{}), ref_lor(has_zero, init));
            RTTS_EQUAL(raze::algorithm::reduce(all_zero, init, std::logical_or<>{}), ref_lor(all_zero, init));
            RTTS_EQUAL(raze::algorithm::reduce(all_zero, init, lor_op), ref_lor(all_zero, init));
            RTTS_EQUAL(raze::algorithm::reduce(has_zero, init, lor_op), ref_lor(has_zero, init));
        }
    }

    // mul via generic lambda
    std::vector<int> mv(64, 1);
    mv[5] = 2; mv[33] = 3; mv[60] = 7;
    RTTS_EQUAL(raze::algorithm::reduce(mv, 1, mul_op), 42);

    // Floating-point min/max/logical_and/logical_or with negative values and -0.0f.
    std::vector<float> vf(100);
    for (size_t i = 0; i < vf.size(); ++i)
        vf[i] = static_cast<float>(static_cast<int>(i) - 50) * 0.5f;
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](vf, 1000.0f, vx::vertical_min), -25.0f);
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](vf, -1000.0f, vx::vertical_max), 24.5f);
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](vf, 1.0f, std::logical_and<>{}), 0.0f);
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](vf, 0.0f, std::logical_or<>{}), 1.0f);

    std::vector<float> neg_zero(64, -0.0f);
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](neg_zero, 0.0f, std::logical_or<>{}), 0.0f);
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](neg_zero, 1.0f, std::logical_and<>{}), 0.0f);
    neg_zero[19] = 0.25f;
    RTTS_EQUAL(raze::algorithm::reduce[opt::associative](neg_zero, 0.0f, std::logical_or<>{}), 1.0f);

    // Negative init for int min/max with empty vector.
    std::vector<int> empty_i;
    RTTS_EQUAL(raze::algorithm::reduce(empty_i, -7, vx::vertical_min), -7);
    RTTS_EQUAL(raze::algorithm::reduce(empty_i, -7, vx::vertical_max), -7);
    RTTS_EQUAL(raze::algorithm::reduce(empty_i, 5, std::logical_and<>{}), 5);
    RTTS_EQUAL(raze::algorithm::reduce(empty_i, 5, std::logical_or<>{}), 5);
};
