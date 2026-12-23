#include <tests/rts/rts.h>
#include <raze/algorithm/copy/Copy.h>
#include <raze/algorithm/copy/CopyN.h>
#include <raze/algorithm/transform/Transform.h>
#include <raze/concurrency/ThreadPool.h>

#include <algorithm>
#include <array>
#include <cstdint>
#include <cstring>
#include <deque>
#include <functional>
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

RTTS_CASE("raze::algorithm::copy and copy_n parallel") {
    raze::concurrency::thread_pool pool(3);

    for (std::size_t n : test_sizes) {
        const auto src = make_seq<int>(n, 11);
        std::vector<int> dst(n, 0), dst_nn(n, 0), dst_r(n, 0), dst_n(n, 0);

        auto r1 = raze::algorithm::copy[opt::par][opt::grain_size<64>](src, dst.begin());
        auto r2 = raze::algorithm::copy[opt::par][opt::no_native][opt::grain_size<64>](src, dst_nn.begin());
        auto r3 = raze::algorithm::copy[opt::pool(pool)][opt::restrict][opt::grain_size<64>](src, dst_r.begin());
        auto r4 = raze::algorithm::copy_n[opt::par][opt::grain_size<64>](src.begin(), static_cast<std::ptrdiff_t>(n), dst_n.begin());
        RTTS_EXPECT(r1.in == src.end() && r1.out == dst.end());
        RTTS_EXPECT(r2.in == src.end() && r2.out == dst_nn.end());
        RTTS_EXPECT(r3.in == src.end() && r3.out == dst_r.end());
        RTTS_EXPECT(r4.in == src.end() && r4.out == dst_n.end());
        RTTS_ALL_EQUAL(dst, src);
        RTTS_ALL_EQUAL(dst_nn, src);
        RTTS_ALL_EQUAL(dst_r, src);
        RTTS_ALL_EQUAL(dst_n, src);

        // Cross-type copy: int32 -> float, int8 -> int16.
        std::vector<float> dst_f(n, 0.0f);
        raze::algorithm::copy[opt::par][opt::grain_size<64>](src, dst_f.begin());
        for (std::size_t i = 0; i < n; ++i)
            RTTS_EQUAL(dst_f[i], static_cast<float>(src[i]));

        const auto src8 = make_seq<std::int8_t>(n, 1);
        std::vector<std::int16_t> dst16(n, 0);
        raze::algorithm::copy[opt::par][opt::grain_size<64>](src8, dst16.begin());
        for (std::size_t i = 0; i < n; ++i)
            RTTS_EQUAL(dst16[i], static_cast<std::int16_t>(src8[i]));

        // Same-element-wise aliasing (in == out).
        auto self = src;
        raze::algorithm::copy[opt::par][opt::grain_size<64>](self, self.begin());
        RTTS_ALL_EQUAL(self, src);

        // Aligned variants.
        auto asrc = make_aligned_seq<int, 64>(n, 9);
        rtts::aligned_buffer<int, 64> adst64(n);
        std::vector<int> udst(n, 0);
        rtts::aligned_buffer<int, 128> asrc128(n), adst128(n);
        std::copy(asrc.begin(), asrc.end(), asrc128.begin());

        raze::algorithm::copy[opt::par][opt::grain_size<64>][opt::aligned<64, 64>](asrc, adst64.begin());
        raze::algorithm::copy[opt::par][opt::grain_size<64>][opt::aligned<64, opt::unaligned>](asrc, udst.begin());
        raze::algorithm::copy[opt::par][opt::grain_size<64>][opt::aligned<128, 128>](asrc128, adst128.begin());
        RTTS_ALL_EQUAL(adst64, asrc);
        RTTS_ALL_EQUAL(udst, asrc);
        RTTS_ALL_EQUAL(adst128, asrc128);

        // std::string copy
        if (n <= 2049) {
            std::vector<std::string> ss(n), sd(n);
            for (std::size_t i = 0; i < n; ++i) ss[i] = "item_" + std::to_string(i);
            raze::algorithm::copy[opt::par][opt::grain_size<64>](ss, sd.begin());
            RTTS_ALL_EQUAL(sd, ss);
        }
    }

    // Partial forward and backward overlap fallback.
    {
        auto v = make_seq<int>(4096, 17);
        auto exp_fwd = v;
        std::memmove(exp_fwd.data(), exp_fwd.data() + 100, (v.size() - 100) * sizeof(int));
        raze::algorithm::copy[opt::par][opt::grain_size<64>](v.begin() + 100, v.end(), v.begin());
        RTTS_ALL_EQUAL(v, exp_fwd);

        auto vb = make_seq<int>(4096, 17);
        auto exp_bwd = vb;
        std::memmove(exp_bwd.data() + 100, exp_bwd.data(), (vb.size() - 100) * sizeof(int));
        raze::algorithm::copy[opt::par][opt::grain_size<64>](vb.begin(), vb.end() - 100, vb.begin() + 100);
        RTTS_ALL_EQUAL(vb, exp_bwd);
    }

    // std::vector<bool>, std::deque.
    std::vector<bool> bs(3000), bd(3000, false);
    for (std::size_t i = 0; i < bs.size(); ++i) bs[i] = (i % 3 == 0);
    raze::algorithm::copy[opt::par][opt::grain_size<64>](bs, bd.begin());
    RTTS_ALL_EQUAL(bd, bs);

    std::deque<int> dqs(3000, 12), dqd(3000, 0);
    raze::algorithm::copy[opt::par][opt::grain_size<64>](dqs, dqd.begin());
    RTTS_ALL_EQUAL(dqd, dqs);

    static_assert([]() constexpr {
        std::array<int, 4> s{ 1, 2, 3, 4 }, d{};
        raze::algorithm::copy[opt::par](s, d.begin());
        return d[0] == 1 && d[3] == 4;
    }());
};

RTTS_CASE("raze::algorithm::transform unary and binary parallel") {
    for (std::size_t n : test_sizes) {
        const auto a = make_seq<int>(n, 1);
        const auto b = make_seq<int>(n, 13);
        std::vector<int> exp_u(n), exp_b(n);
        for (std::size_t i = 0; i < n; ++i) {
            exp_u[i] = a[i] * 3 + 1;
            exp_b[i] = a[i] + b[i];
        }

        std::vector<int> out_u(n), out_b(n);
        raze::algorithm::transform[opt::par][opt::grain_size<64>](a, out_u.begin(), [](auto x) { return x * 3 + 1; });
        RTTS_ALL_EQUAL(out_u, exp_u);

        raze::algorithm::transform[opt::par][opt::restrict][opt::grain_size<64>](
            a, b, out_b.begin(), [](auto x, auto y) { return x + y; });
        RTTS_ALL_EQUAL(out_b, exp_b);

        // In-place aliasing: in == out, in1 == out, in2 == out.
        auto in_place_u = a;
        raze::algorithm::transform[opt::par][opt::grain_size<64>](in_place_u, in_place_u.begin(), [](auto x) { return x * 3 + 1; });
        RTTS_ALL_EQUAL(in_place_u, exp_u);

        auto in_place_1 = a;
        raze::algorithm::transform[opt::par][opt::grain_size<64>](in_place_1, b, in_place_1.begin(), [](auto x, auto y) { return x + y; });
        RTTS_ALL_EQUAL(in_place_1, exp_b);

        auto in_place_2 = b;
        raze::algorithm::transform[opt::par][opt::grain_size<64>](a, in_place_2, in_place_2.begin(), [](auto x, auto y) { return x + y; });
        RTTS_ALL_EQUAL(in_place_2, exp_b);

        // Mixed-type binary transform + strict_types.
        std::vector<float> bf(n);
        for (std::size_t i = 0; i < n; ++i) bf[i] = static_cast<float>(b[i]) * 0.5f;
        std::vector<double> out_d(n), out_strict(n);
        raze::algorithm::transform[opt::par][opt::grain_size<64>](
            a, bf, out_d.begin(), [](auto x, auto y) { return x + y; });
        raze::algorithm::transform[opt::par][opt::strict_types][opt::grain_size<64>](
            a, bf, out_strict.begin(), [](int x, float y) { return static_cast<double>(x) + static_cast<double>(y); });
        for (std::size_t i = 0; i < n; ++i) {
            const double exp_m = static_cast<double>(a[i]) + static_cast<double>(bf[i]);
            RTTS_EQUAL(out_d[i], static_cast<double>(static_cast<float>(a[i]) + bf[i]));
            RTTS_EQUAL(out_strict[i], exp_m);
        }

        // Aligned<64, unaligned, 32> and aligned<128, 128>
        auto aa64 = make_aligned_seq<int, 64>(n, 1);
        rtts::aligned_buffer<int, 32> aout32(n);
        raze::algorithm::transform[opt::par][opt::grain_size<64>][opt::aligned<64, opt::unaligned, 32>](
            aa64, b, aout32.begin(), [](auto x, auto y) { return x + y; });
        RTTS_ALL_EQUAL(aout32, exp_b);

        auto aa128 = make_aligned_seq<int, 128>(n, 1);
        rtts::aligned_buffer<int, 128> aout128(n);
        raze::algorithm::transform[opt::par][opt::grain_size<64>][opt::aligned<128, 128>](
            aa128, aout128.begin(), [](auto x) { return x * 3 + 1; });
        RTTS_ALL_EQUAL(aout128, exp_u);
    }

    // Unequal binary lengths.
    {
        const auto a = make_seq<int>(5000, 1);
        const auto b = make_seq<int>(3000, 2);
        std::vector<int> out(3000, 0);
        auto res = raze::algorithm::transform[opt::par][opt::grain_size<64>](
            a, b, out.begin(), [](auto x, auto y) { return x + y; });
        RTTS_EXPECT(res.in1 == a.begin() + 3000);
        RTTS_EXPECT(res.in2 == b.end());
        RTTS_EXPECT(res.out == out.end());
        for (std::size_t i = 0; i < 3000; ++i)
            RTTS_EQUAL(out[i], a[i] + b[i]);
    }

    // Partial overlap fallback.
    {
        auto v = make_seq<int>(4096, 7);
        auto exp = v;
        for (std::size_t i = 0; i < v.size() - 50; ++i)
            exp[i] = exp[i + 50] + 2;
        raze::algorithm::transform[opt::par][opt::grain_size<64>](
            v.begin() + 50, v.end(), v.begin(), [](auto x) { return x + 2; });
        RTTS_ALL_EQUAL(v, exp);
    }

    std::deque<int> dqa(3000, 3), dqb(3000, 4), dqo(3000, 0);
    raze::algorithm::transform[opt::par][opt::grain_size<64>](dqa, dqb, dqo.begin(), std::plus<>{});
    RTTS_EQUAL(dqo.front(), 7);
    RTTS_EQUAL(dqo.back(), 7);
};

