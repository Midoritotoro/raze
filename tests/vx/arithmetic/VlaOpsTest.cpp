#include <tests/rts/rts.h>
#include <raze/vx/DynamicSimd.h>
#include <raze/vx/Algorithm.h>

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <type_traits>
#include <vector>

RAZE_TEST_NAMESPACE_BEGIN

#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE

namespace {

template <class T>
bool lane_eq(T a, T b) noexcept {
    if constexpr (std::floating_point<T>) {
        if (std::isnan(b))
            return std::isnan(a);
        return a == b;
    }
    else {
        return a == b;
    }
}

template <class T>
void verify_buf(const std::vector<T>& got, const std::vector<T>& expected) {
    RTTS_EXPECT(got.size() == expected.size());
    for (std::size_t i = 0; i < expected.size(); ++i)
        RTTS_EXPECT(lane_eq(got[i], expected[i]));
}

template <class T>
void test_vla_type() {
    namespace vx = raze::vx;
    namespace opt = raze::options;
    using Tag = vx::vla_tag<T>;

    const std::size_t n = static_cast<std::size_t>(vx::size<Tag>());
    RTTS_EXPECT(n >= 1);

    std::vector<T> a_buf(n), b_buf(n), src_buf(n), out_buf(n), exp_buf(n);
    std::vector<std::uint8_t> m_buf(n);

    for (std::size_t i = 0; i < n; ++i) {
        a_buf[i] = static_cast<T>(static_cast<int>(i % 13) - 6);
        if (a_buf[i] == T(0))
            a_buf[i] = T(3);
        b_buf[i] = static_cast<T>(static_cast<int>((i % 5) + 1));
        src_buf[i] = static_cast<T>(static_cast<int>((i % 7) + 10));
        m_buf[i] = ((i % 3) != 0) ? 1 : 0;
    }

    auto va = vx::load<Tag>(a_buf.data());
    auto vb = vx::load<Tag>(b_buf.data());
    auto vsrc = vx::load<Tag>(src_buf.data());

    // Construction: zero, broadcast, all_bits, store/load
    {
        auto vz = vx::zero<Tag>();
        vx::store(out_buf.data(), vz);
        std::fill(exp_buf.begin(), exp_buf.end(), T(0));
        verify_buf(out_buf, exp_buf);

        const T s = T(7);
        auto vbr = vx::broadcast<Tag>(s);
        vx::store(out_buf.data(), vbr);
        std::fill(exp_buf.begin(), exp_buf.end(), s);
        verify_buf(out_buf, exp_buf);

        if constexpr (std::is_integral_v<T>) {
            auto vab = vx::all_bits<Tag>();
            vx::store(out_buf.data(), vab);
            std::fill(exp_buf.begin(), exp_buf.end(), static_cast<T>(~std::make_unsigned_t<T>(0)));
            verify_buf(out_buf, exp_buf);
        }
    }

    // Build dmask / vla_pred masks
    auto m_gt = vx::is_greater(va, vx::zero<Tag>());
    auto m_le = vx::is_less_equal(va, vx::zero<Tag>());
    auto m_eq = vx::is_equal(va, vb);
    auto m_ne = vx::is_not_equal(va, vb);
    auto m_lt = vx::is_less(va, vb);
    auto m_ge = vx::is_greater_equal(va, vb);
    auto p_half = vx::vla_first_n<Tag>(n / 2);
    auto p_while = vx::vla_whilelt<Tag>(std::size_t(0), n > 1 ? n - 1 : n);

    // Mask queries with vla_pred & dmask
    {
        auto typed = [](const auto& m) {
#if __RAZE_SVE_VLA_ACTIVE
            return vx::vla_pred<T>{ m };
#else
            return m;
#endif
        };

        auto m_and = vx::bit_and(m_gt, m_le);
        auto m_or = vx::bit_or(m_gt, m_le);
        auto m_eq_not = vx::bit_xor(m_gt, vx::bit_not(m_le));

        RTTS_EXPECT(vx::any_of(typed(m_gt)) || vx::none_of(typed(m_gt)));
        RTTS_EXPECT(!vx::all_of(typed(m_and)));
        RTTS_EXPECT(vx::none_of(typed(m_and)));
        RTTS_EXPECT(vx::all_of(typed(m_or)));
        RTTS_EXPECT(vx::none_of(typed(m_eq_not)));

        if (n >= 2) {
            RTTS_EXPECT(vx::count_set(typed(p_half)) == static_cast<raze::i32>(n / 2));
            RTTS_EXPECT(vx::count_set(typed(p_while)) == static_cast<raze::i32>(n - 1));
            RTTS_EXPECT(vx::find_first_set(typed(p_half)) == 0 || (n / 2 == 0));
            RTTS_EXPECT(vx::find_first_not_set(typed(p_half)) == static_cast<raze::i32>(n / 2));
            if (n / 2 > 0) {
                RTTS_EXPECT(vx::find_last_set(typed(p_half)) >= 0);
                RTTS_EXPECT(vx::is_contiguous(typed(p_half), 0, static_cast<raze::i32>(n / 2)));
                auto cf = vx::clear_first(typed(p_half));
                RTTS_EXPECT(vx::count_set(typed(cf)) == static_cast<raze::i32>(n / 2 - 1));
                auto cl = vx::clear_last(typed(p_half));
                RTTS_EXPECT(vx::count_set(typed(cl)) == static_cast<raze::i32>(n / 2 - 1));
                if (n >= 4 && (n / 2) >= 2) {
                    RTTS_EXPECT(vx::find_next_set(typed(p_half), 0) == 1);
                }
            }
            RTTS_EXPECT(vx::find_last_not_set(typed(p_half)) >= 0);
        }
        auto fn = vx::first_n(static_cast<raze::i32>(n / 2), opt::as<Tag>{});
        RTTS_EXPECT(vx::count_set(typed(fn)) == static_cast<raze::i32>(n / 2));
    }

    // Masked load & store (both dmask and vla_pred)
    {
        auto vl_z = vx::load<Tag>[p_half](a_buf.data());
        vx::store(out_buf.data(), vl_z);
        // vla_pred zero-masked loads are tail-agnostic on RVV; only active lanes are defined.
        for (std::size_t i = 0; i < n / 2; ++i)
            RTTS_EXPECT(out_buf[i] == a_buf[i]);

        auto vl_dz = vx::load<Tag>[m_gt](a_buf.data());
        vx::store(out_buf.data(), vl_dz);
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (a_buf[i] > T(0)) ? a_buf[i] : T(0);
        verify_buf(out_buf, exp_buf);

        auto vl_m = vx::load<Tag>[p_half, vsrc](a_buf.data());
        vx::store(out_buf.data(), vl_m);
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (i < n / 2) ? a_buf[i] : src_buf[i];
        verify_buf(out_buf, exp_buf);

        std::fill(out_buf.begin(), out_buf.end(), T(99));
        vx::store[p_half](out_buf.data(), va);
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (i < n / 2) ? a_buf[i] : T(99);
        verify_buf(out_buf, exp_buf);
    }

    // Arithmetic VV / VS / SV + [m] / [m, src]
    {
        auto check_bin_vv = [&](auto fn, auto scalar_fn) {
            vx::store(out_buf.data(), fn(va, vb));
            for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(scalar_fn(a_buf[i], b_buf[i]));
            verify_buf(out_buf, exp_buf);

            vx::store(out_buf.data(), fn[m_gt](va, vb));
            for (std::size_t i = 0; i < n; ++i)
                exp_buf[i] = (a_buf[i] > T(0)) ? static_cast<T>(scalar_fn(a_buf[i], b_buf[i])) : T(0);
            verify_buf(out_buf, exp_buf);

            vx::store(out_buf.data(), fn[m_gt, vsrc](va, vb));
            for (std::size_t i = 0; i < n; ++i)
                exp_buf[i] = (a_buf[i] > T(0)) ? static_cast<T>(scalar_fn(a_buf[i], b_buf[i])) : src_buf[i];
            verify_buf(out_buf, exp_buf);

            vx::store(out_buf.data(), fn[p_half, T(4)](va, vb));
            for (std::size_t i = 0; i < n; ++i)
                exp_buf[i] = (i < n / 2) ? static_cast<T>(scalar_fn(a_buf[i], b_buf[i])) : T(4);
            verify_buf(out_buf, exp_buf);
        };

        check_bin_vv(vx::add, [](T x, T y) { return static_cast<T>(x + y); });
        check_bin_vv(vx::sub, [](T x, T y) { return static_cast<T>(x - y); });
        check_bin_vv(vx::mul, [](T x, T y) { return static_cast<T>(x * y); });
        check_bin_vv(vx::div, [](T x, T y) { return static_cast<T>(x / y); });
        check_bin_vv(vx::vmin, [](T x, T y) { return x < y ? x : y; });
        check_bin_vv(vx::vmax, [](T x, T y) { return x > y ? x : y; });

        if constexpr (std::is_integral_v<T>) {
            check_bin_vv(vx::rem, [](T x, T y) { return static_cast<T>(x % y); });
        }

        // VS / SV
        vx::store(out_buf.data(), vx::add(va, T(3)));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(a_buf[i] + T(3));
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::sub(T(20), vb));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(T(20) - b_buf[i]);
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::neg(va));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(-a_buf[i]);
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::neg[m_gt, vsrc](va));
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (a_buf[i] > T(0)) ? static_cast<T>(-a_buf[i]) : src_buf[i];
        verify_buf(out_buf, exp_buf);
    }

    // Equal-width convert (+ [saturated])
    if constexpr (std::is_same_v<T, raze::i32>) {
        auto vf = vx::convert<raze::f32>(va);
        std::vector<raze::f32> fbuf(n);
        vx::store(fbuf.data(), vf);
        for (std::size_t i = 0; i < n; ++i)
            RTTS_EXPECT(fbuf[i] == static_cast<raze::f32>(a_buf[i]));

        auto vi = vx::convert<raze::i32>[vx::saturated](vf);
        vx::store(out_buf.data(), vi);
        verify_buf(out_buf, a_buf);
    }

    // Bitwise VV / VS / SV + mask bitwise + shifts + ternarylogic
    {
        auto vand = vx::bit_and(va, vb);
        auto vor = vx::bit_or(va, vb);
        auto vxor = vx::bit_xor(va, vb);
        auto vnot = vx::bit_not(va);
        auto van = vx::bit_andnot(va, vb);
        auto vna = vx::bit_notand(va, vb);
        auto vtern = vx::ternarylogic(va, vb, vsrc, std::integral_constant<raze::u8, 0x96>{});
        (void)vand; (void)vor; (void)vxor; (void)vnot; (void)van; (void)vna; (void)vtern;

        if constexpr (std::is_integral_v<T>) {
            auto shl_c = vx::bit_shl(vb, std::integral_constant<raze::i32, 2>{});
            auto shr_c = vx::bit_shr(vb, std::integral_constant<raze::i32, 1>{});
            auto shl_r = vx::bit_shl(vb, 2);
            auto shr_r = vx::bit_shr(vb, 1);
            vx::store(out_buf.data(), shl_c);
            for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(b_buf[i] << 2);
            verify_buf(out_buf, exp_buf);
            vx::store(out_buf.data(), shl_r);
            verify_buf(out_buf, exp_buf);

            vx::store(out_buf.data(), shr_c);
            for (std::size_t i = 0; i < n; ++i) exp_buf[i] = static_cast<T>(b_buf[i] >> 1);
            verify_buf(out_buf, exp_buf);
            vx::store(out_buf.data(), shr_r);
            verify_buf(out_buf, exp_buf);
        }

        // Mask bitwise ops
        auto typed = [](const auto& m) {
#if __RAZE_SVE_VLA_ACTIVE
            return vx::vla_pred<T>{ m };
#else
            return m;
#endif
        };
        auto mx = vx::bit_xor(m_eq, m_ne);
        RTTS_EXPECT(vx::all_of(typed(mx)));
        auto man = vx::bit_andnot(m_ge, m_lt);
        auto man_diff = vx::bit_xor(man, m_ge);
        RTTS_EXPECT(vx::none_of(typed(man_diff)));
        auto mna = vx::bit_notand(m_lt, m_ge);
        auto mna_diff = vx::bit_xor(mna, m_ge);
        RTTS_EXPECT(vx::none_of(typed(mna_diff)));
        auto mt = vx::ternarylogic(m_gt, m_eq, m_lt, std::integral_constant<raze::u8, 0xCA>{});
        (void)mt;
    }

    // Select & CompressStore
    {
        auto vsel = vx::select(m_gt, va, vb);
        vx::store(out_buf.data(), vsel);
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (a_buf[i] > T(0)) ? a_buf[i] : b_buf[i];
        verify_buf(out_buf, exp_buf);

        auto vsel2 = vx::select[m_gt](va);
        vx::store(out_buf.data(), vsel2);
        for (std::size_t i = 0; i < n; ++i)
            exp_buf[i] = (a_buf[i] > T(0)) ? a_buf[i] : T(0);
        verify_buf(out_buf, exp_buf);

        // compress_store writes lanes where mask[i] == false
        std::vector<T> comp_out(n, T(0));
        auto* end_ptr = vx::compress_store(comp_out.data(), vb, p_half);
        const std::size_t kept = n - (n / 2);
        RTTS_EXPECT(static_cast<std::size_t>(end_ptr - comp_out.data()) == kept);
        for (std::size_t i = 0; i < kept; ++i)
            RTTS_EXPECT(lane_eq(comp_out[i], b_buf[(n / 2) + i]));
    }

    // Reductions: hsum, hmin, hmax, fold
    {
        auto s = vx::hsum(vb);
        using SumT = decltype(s);
        SumT s_exp = SumT(0);
        T f_exp = T(0);
        for (std::size_t i = 0; i < n; ++i) {
            s_exp = static_cast<SumT>(s_exp + static_cast<SumT>(b_buf[i]));
            f_exp = static_cast<T>(f_exp + b_buf[i]);
        }
        RTTS_EXPECT(lane_eq(s, s_exp));

        auto mn = vx::hmin(vb);
        auto mx = vx::hmax(vb);
        T mn_exp = b_buf[0], mx_exp = b_buf[0];
        for (std::size_t i = 1; i < n; ++i) {
            if (b_buf[i] < mn_exp) mn_exp = b_buf[i];
            if (b_buf[i] > mx_exp) mx_exp = b_buf[i];
        }
        RTTS_EXPECT(lane_eq(mn, mn_exp));
        RTTS_EXPECT(lane_eq(mx, mx_exp));

        auto f_s = vx::fold(vb, [](auto x, auto y) { return vx::add(x, y); });
        RTTS_EXPECT(lane_eq(f_s, f_exp));

        auto f_u = vx::fold[vx::uniform](vb, [](auto x, auto y) { return vx::add(x, y); });
        vx::store(out_buf.data(), f_u);
        std::fill(exp_buf.begin(), exp_buf.end(), f_exp);
        verify_buf(out_buf, exp_buf);
    }

    // Shuffles: reverse, splat, slide_left, slide_right, slide_left_merge, slide_right_merge, rotate_left, rotate_right, swap_adjacent
    {
        vx::store(out_buf.data(), vx::reverse(vb));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = b_buf[n - 1 - i];
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::splat<0>(vb));
        std::fill(exp_buf.begin(), exp_buf.end(), b_buf[0]);
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::slide_left(vb, std::integral_constant<raze::sizetype, 1>{}));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = (i + 1 < n) ? b_buf[i + 1] : T(0);
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::slide_right(vb, std::integral_constant<raze::sizetype, 1>{}));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = (i > 0) ? b_buf[i - 1] : T(0);
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::slide_left_merge(va, vb, std::integral_constant<raze::sizetype, 1>{}));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = (i + 1 < n) ? a_buf[i + 1] : b_buf[0];
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::slide_right_merge(va, vb, std::integral_constant<raze::sizetype, 1>{}));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = (i > 0) ? a_buf[i - 1] : b_buf[n - 1];
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::rotate_left(vb, std::integral_constant<raze::sizetype, 1>{}));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = b_buf[(i + 1) % n];
        verify_buf(out_buf, exp_buf);

        vx::store(out_buf.data(), vx::rotate_right(vb, 1));
        for (std::size_t i = 0; i < n; ++i) exp_buf[i] = b_buf[(i + n - (1 % n)) % n];
        verify_buf(out_buf, exp_buf);

        if (n >= 2) {
            vx::store(out_buf.data(), vx::swap_adjacent(vb, std::integral_constant<raze::sizetype, 1>{}));
            for (std::size_t i = 0; i + 1 < n; i += 2) {
                exp_buf[i] = b_buf[i + 1];
                exp_buf[i + 1] = b_buf[i];
            }
            if ((n & 1) != 0)
                exp_buf[n - 1] = b_buf[n - 1];
            verify_buf(out_buf, exp_buf);
        }
    }
}

} // namespace

#endif

RTTS_CASE("raze::vx::vla_unified_ops") {
#if __RAZE_SVE_VLA_ACTIVE || __RAZE_RVV_VLA_ACTIVE
    test_vla_type<raze::i8>();
    test_vla_type<raze::u8>();
    test_vla_type<raze::i16>();
    test_vla_type<raze::u16>();
    test_vla_type<raze::i32>();
    test_vla_type<raze::u32>();
    test_vla_type<raze::i64>();
    test_vla_type<raze::u64>();
    test_vla_type<raze::f32>();
    test_vla_type<raze::f64>();
#else
    RTTS_EXPECT(true);
#endif
};

RAZE_TEST_NAMESPACE_END
