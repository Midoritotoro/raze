#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>
#include <raze/meta/EvalExpr.h>

RAZE_TEST_NAMESPACE_BEGIN

namespace {
    template <class Op, class Arg>
    concept can_subscript_single = requires(const Op& op, const Arg& arg) {
        op[arg];
    };

    template <class Op, class A, class B>
    concept can_subscript_chained = requires(const Op& op, const A& a, const B& b) {
        op[a][b];
    };
}

RTTS_CASE_TPL("raze::vx::conditional_syntax_cpp20", rtts::simd::all_simd_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using Mask = typename V::mask_type;
    namespace opt = raze::options;

    constexpr size_t N = V::size();
    alignas(64) T a_arr[N];
    alignas(64) T b_arr[N];
    alignas(64) T src_arr[N];
    alignas(64) T out_arr[N];

    for (size_t i = 0; i < N; ++i) {
        a_arr[i] = T(i + 1);
        b_arr[i] = T(2);
        src_arr[i] = T(100 + i);
    }

    V a = raze::vx::load<V>(a_arr);
    V b = raze::vx::load<V>(b_arr);
    V src = raze::vx::load<V>(src_arr);
    Mask m = rtts::simd::make_random_mask<Mask>();

    // Bare alternative without mask must be rejected at compile time.
    static_assert(!can_subscript_single<decltype(raze::vx::add), V>);
    static_assert(!can_subscript_single<decltype(raze::vx::select), V>);
    static_assert(!can_subscript_single<decltype(raze::vx::horizontal_max), V>);
    static_assert(!can_subscript_single<decltype(raze::math::abs), int>);

    // Chained [m][v] is valid, but reversed [v][m] or extra [m][v][v] must be rejected.
    static_assert(can_subscript_chained<decltype(raze::vx::add), Mask, V>);
    static_assert(!can_subscript_chained<decltype(raze::vx::add), V, Mask>);
    static_assert(!requires { raze::vx::add[m][src][src]; });

    // 1. Standard C++20/C++23 chained merge op[m][src]
    {
        V res = raze::vx::add[m][src](a, b);
        V exp = raze::vx::add[opt::or_(m, src)](a, b);
        RTTS_EXPECT(raze::vx::all_of(res == exp));

        V sel = raze::vx::select[m][src](a);
        for (size_t i = 0; i < N; ++i)
            RTTS_EXPECT(sel[i] == (m[i] ? a[i] : src[i]));
    }

    // 2. Chained [m][v] combined with extra options (before or between mask and src)
    {
        V loaded1 = raze::vx::load<V>[raze::vx::aligned][m][src](a_arr);
        V loaded2 = raze::vx::load<V>[m][raze::vx::aligned][src](a_arr);
        for (size_t i = 0; i < N; ++i) {
            T expected = m[i] ? a_arr[i] : src_arr[i];
            RTTS_EXPECT(loaded1[i] == expected);
            RTTS_EXPECT(loaded2[i] == expected);
        }

        std::fill_n(out_arr, N, T(55));
        raze::vx::store[raze::vx::aligned][m](out_arr, src);
        for (size_t i = 0; i < N; ++i)
            RTTS_EXPECT(out_arr[i] == (m[i] ? src_arr[i] : T(55)));

        raze::vx::store[raze::vx::aligned][m][a](out_arr, src);
        for (size_t i = 0; i < N; ++i)
            RTTS_EXPECT(out_arr[i] == (m[i] ? src_arr[i] : a_arr[i]));
    }

    // 3. Lazy expressions: [expr_m][src], [expr_m][expr_src], [m][expr_src]
    {
        auto p_a = raze::meta::placeholder<0>{};
        auto p_b = raze::meta::placeholder<1>{};
        auto p_s = raze::meta::placeholder<2>{};
        auto expr_m = (p_a > T(N / 2));

        auto e1 = raze::vx::add[expr_m][src](p_a, p_b);
        auto e2 = raze::vx::add[expr_m][p_s](p_a, p_b);
        auto e3 = raze::vx::add[m][p_s](p_a, p_b);

        V r1 = raze::meta::eval_expr(e1, a, b);
        V r2 = raze::meta::eval_expr(e2, a, b, src);
        V r3 = raze::meta::eval_expr(e3, a, b, src);

        for (size_t i = 0; i < N; ++i) {
            bool cond = a_arr[i] > T(N / 2);
            T sum = static_cast<T>(a_arr[i] + b_arr[i]);
            RTTS_EXPECT(r1[i] == (cond ? sum : src_arr[i]));
            RTTS_EXPECT(r2[i] == (cond ? sum : src_arr[i]));
            RTTS_EXPECT(r3[i] == (m[i] ? sum : src_arr[i]));
        }
    }

#if raze_has_cxx23 && defined(__cpp_multidimensional_subscript) && __cpp_multidimensional_subscript >= 202110L
    // 4. C++23 backward compatibility: op[m, v], op[v, m], and lazy op[expr_m, expr_v]
    {
        V c1 = raze::vx::add[m, src](a, b);
        V c2 = raze::vx::add[src, m](a, b);
        V chained = raze::vx::add[m][src](a, b);
        RTTS_EXPECT(raze::vx::all_of(c1 == chained));
        RTTS_EXPECT(raze::vx::all_of(c2 == chained));

        auto p_a = raze::meta::placeholder<0>{};
        auto p_b = raze::meta::placeholder<1>{};
        auto p_s = raze::meta::placeholder<2>{};
        auto ec = raze::vx::add[p_a > T(N / 2), p_s](p_a, p_b);
        V rc = raze::meta::eval_expr(ec, a, b, src);
        for (size_t i = 0; i < N; ++i) {
            bool cond = a_arr[i] > T(N / 2);
            RTTS_EXPECT(rc[i] == (cond ? static_cast<T>(a_arr[i] + b_arr[i]) : src_arr[i]));
        }
    }
#endif
};

RTTS_CASE("raze::math::scalar_conditional_syntax_cpp20") {
    RTTS_EXPECT(raze::math::abs[true][-99](-42) == 42);
    RTTS_EXPECT(raze::math::abs[false][-99](-42) == -99);
    RTTS_EXPECT(raze::math::abs[true](-42) == 42);
    RTTS_EXPECT(raze::math::abs[false](-42) == 0);
};

RAZE_TEST_NAMESPACE_END

