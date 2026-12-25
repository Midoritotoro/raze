#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/math/Math.h>
#include <limits>
#include <random>
#include <vector>

RAZE_TEST_NAMESPACE_BEGIN

namespace {

template <class T>
T ref_add_sat(T a, T b) noexcept {
    if constexpr (std::floating_point<T>) return a + b;
    else if constexpr (std::is_unsigned_v<T>) { const T r = static_cast<T>(a + b); return r < a ? std::numeric_limits<T>::max() : r; }
    else {
        using U = std::make_unsigned_t<T>;
        const T r = static_cast<T>(static_cast<U>(a) + static_cast<U>(b));
        return (((a ^ r) & (b ^ r)) < 0) ? (a < 0 ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max()) : r;
    }
}

template <class T>
T ref_sub_sat(T a, T b) noexcept {
    if constexpr (std::floating_point<T>) return a - b;
    else if constexpr (std::is_unsigned_v<T>) return a < b ? T(0) : static_cast<T>(a - b);
    else {
        using U = std::make_unsigned_t<T>;
        const T r = static_cast<T>(static_cast<U>(a) - static_cast<U>(b));
        return (((a ^ b) & (a ^ r)) < 0) ? (a < 0 ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max()) : r;
    }
}

template <class T>
T ref_mul_sat(T a, T b) noexcept { return raze::vx::cpu_scalar_ops<T>::mul_sat(a, b); }

template <class T>
T ref_div_sat(T a, T b) noexcept { return raze::vx::cpu_scalar_ops<T>::div_sat(a, b); }

template <class T>
T ref_neg_sat(T a) noexcept { return raze::vx::cpu_scalar_ops<T>::neg_sat(a); }

template <class T>
T ref_abs_sat(T a) noexcept { return raze::vx::cpu_scalar_ops<T>::abs_sat(a); }

template <class T>
T ref_fma_sat(T a, T b, T c) noexcept { return raze::vx::cpu_scalar_ops<T>::fma_sat(a, b, c); }

template <class T>
T ref_fms_sat(T a, T b, T c) noexcept { return raze::vx::cpu_scalar_ops<T>::fms_sat(a, b, c); }

template <class T>
T ref_shl_sat(T a, raze::u32 sh) noexcept { return raze::vx::cpu_shl_sat_elem(a, sh); }

template <class T>
std::vector<T> edge_values() {
    using lim = std::numeric_limits<T>;
    if constexpr (std::floating_point<T>)
        return { T(0), T(-1.5), T(1.5), T(100.0), T(-100.0) };
    else if constexpr (std::is_unsigned_v<T>)
        return { T(0), T(1), T(2), T(15), T(lim::max() / 2), T(lim::max() / 2 + 1), T(lim::max() - 1), lim::max() };
    else
        return { lim::min(), static_cast<T>(lim::min() + 1), static_cast<T>(lim::min() / 2), T(-2), T(-1),
                 T(0), T(1), T(2), static_cast<T>(lim::max() / 2), static_cast<T>(lim::max() - 1), lim::max() };
}

} // namespace

RTTS_CASE_TPL("raze::vx::saturated_arithmetic", rtts::simd::all_simd_infos)
<class Simd>(rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    using Mask = typename V::mask_type;
    constexpr size_t N = V::size();
    namespace vx = raze::vx;
    namespace math = raze::math;

    const auto edges = edge_values<T>();
    alignas(alignof(V)) T a[N], b[N], c[N], src[N];
    for (size_t i = 0; i < N; ++i) {
        a[i] = edges[i % edges.size()];
        b[i] = edges[(i * 3 + 1) % edges.size()];
        c[i] = edges[(i * 5 + 2) % edges.size()];
        src[i] = T(7);
    }

    auto check_batch = [&]() {
        const V va = vx::load<V>(a), vb = vx::load<V>(b), vc = vx::load<V>(c), vsrc = vx::load<V>(src);
        const Mask m = rtts::simd::make_alternating_mask<Mask>();

        RTTS_ALL_VALIDATE_VECTOR(vx::add[vx::saturated](va, vb), [&](size_t i) { return ref_add_sat(a[i], b[i]); });
        RTTS_ALL_VALIDATE_VECTOR(vx::add[vx::saturated][m](va, vb), [&](size_t i) { return m[i] ? ref_add_sat(a[i], b[i]) : T(0); });
        RTTS_ALL_VALIDATE_VECTOR(vx::add[vx::saturated][m][vsrc](va, vb), [&](size_t i) { return m[i] ? ref_add_sat(a[i], b[i]) : src[i]; });

        RTTS_ALL_VALIDATE_VECTOR(vx::sub[vx::saturated](va, vb), [&](size_t i) { return ref_sub_sat(a[i], b[i]); });
        RTTS_ALL_VALIDATE_VECTOR(vx::sub[vx::saturated][m](va, vb), [&](size_t i) { return m[i] ? ref_sub_sat(a[i], b[i]) : T(0); });
        RTTS_ALL_VALIDATE_VECTOR(vx::sub[vx::saturated][m][vsrc](va, vb), [&](size_t i) { return m[i] ? ref_sub_sat(a[i], b[i]) : src[i]; });

        RTTS_ALL_VALIDATE_VECTOR(vx::mul[vx::saturated](va, vb), [&](size_t i) { return ref_mul_sat(a[i], b[i]); });
        RTTS_ALL_VALIDATE_VECTOR(vx::mul[vx::saturated][m](va, vb), [&](size_t i) { return m[i] ? ref_mul_sat(a[i], b[i]) : T(0); });
        RTTS_ALL_VALIDATE_VECTOR(vx::mul[vx::saturated][m][vsrc](va, vb), [&](size_t i) { return m[i] ? ref_mul_sat(a[i], b[i]) : src[i]; });

        if constexpr (std::is_integral_v<T>) {
            RTTS_ALL_VALIDATE_VECTOR(vx::div[vx::saturated](va, vb), [&](size_t i) { return ref_div_sat(a[i], b[i]); });
            RTTS_ALL_VALIDATE_VECTOR(vx::div[vx::saturated][m](va, vb), [&](size_t i) { return m[i] ? ref_div_sat(a[i], b[i]) : T(0); });
            RTTS_ALL_VALIDATE_VECTOR(vx::div[vx::saturated][m][vsrc](va, vb), [&](size_t i) { return m[i] ? ref_div_sat(a[i], b[i]) : src[i]; });
            RTTS_ALL_VALIDATE_VECTOR(vx::div[vx::saturated](va, T(0)), [&](size_t i) { return ref_div_sat(a[i], T(0)); });
        }

        RTTS_ALL_VALIDATE_VECTOR(vx::neg[vx::saturated](va), [&](size_t i) { return ref_neg_sat(a[i]); });
        RTTS_ALL_VALIDATE_VECTOR(vx::neg[vx::saturated][m](va), [&](size_t i) { return m[i] ? ref_neg_sat(a[i]) : T(0); });
        RTTS_ALL_VALIDATE_VECTOR(vx::neg[vx::saturated][m][vsrc](va), [&](size_t i) { return m[i] ? ref_neg_sat(a[i]) : src[i]; });

        RTTS_ALL_VALIDATE_VECTOR(math::abs[math::saturated](va), [&](size_t i) { return ref_abs_sat(a[i]); });
        RTTS_ALL_VALIDATE_VECTOR(math::abs[math::saturated][m](va), [&](size_t i) { return m[i] ? ref_abs_sat(a[i]) : T(0); });
        RTTS_ALL_VALIDATE_VECTOR(math::abs[math::saturated][m][vsrc](va), [&](size_t i) { return m[i] ? ref_abs_sat(a[i]) : src[i]; });

        RTTS_ALL_VALIDATE_VECTOR(math::fma[math::saturated](va, vb, vc), [&](size_t i) { return ref_fma_sat(a[i], b[i], c[i]); });
        RTTS_ALL_VALIDATE_VECTOR(math::fms[math::saturated](va, vb, vc), [&](size_t i) { return ref_fms_sat(a[i], b[i], c[i]); });

        if constexpr (std::is_integral_v<T>) {
            constexpr raze::u32 W = sizeof(T) * 8;
            for (const raze::u32 sh : { 0u, 1u, 2u, W - 2u, W - 1u, W, W + 5u }) {
                RTTS_ALL_VALIDATE_VECTOR(vx::bit_shl[vx::saturated](va, sh), [&](size_t i) { return ref_shl_sat(a[i], sh); });
                RTTS_ALL_VALIDATE_VECTOR(vx::bit_shl[vx::saturated][m][vsrc](va, sh), [&](size_t i) { return m[i] ? ref_shl_sat(a[i], sh) : src[i]; });
            }
        }
    };

    check_batch();

    std::mt19937_64 rng(0x5A7001ULL + sizeof(T) * 17 + N);
    for (size_t t = 0; t < 20; ++t) {
        for (size_t i = 0; i < N; ++i) {
            a[i] = edges[rng() % edges.size()];
            b[i] = edges[rng() % edges.size()];
            c[i] = edges[rng() % edges.size()];
        }
        check_batch();
    }
};

RTTS_CASE("raze::vx::saturated_constexpr_scalar") {
    namespace vx = raze::vx;
    namespace math = raze::math;
    static_assert(vx::add[vx::saturated](raze::i8(120), raze::i8(20)) == raze::i8(127));
    static_assert(vx::add[vx::saturated](raze::i8(-120), raze::i8(-20)) == raze::i8(-128));
    static_assert(vx::add[vx::saturated](raze::u8(250), raze::u8(20)) == raze::u8(255));
    static_assert(vx::sub[vx::saturated](raze::u8(5), raze::u8(20)) == raze::u8(0));
    static_assert(vx::sub[vx::saturated](raze::i8(-120), raze::i8(20)) == raze::i8(-128));
    static_assert(vx::mul[vx::saturated](raze::u8(20), raze::u8(20)) == raze::u8(255));
    static_assert(vx::mul[vx::saturated](raze::i8(-128), raze::i8(-1)) == raze::i8(127));
    static_assert(vx::div[vx::saturated](raze::i32(INT32_MIN), raze::i32(-1)) == raze::i32(INT32_MAX));
    static_assert(vx::div[vx::saturated](raze::u32(10), raze::u32(0)) == UINT32_MAX);
    static_assert(vx::neg[vx::saturated](raze::i32(INT32_MIN)) == raze::i32(INT32_MAX));
    static_assert(vx::neg[vx::saturated](raze::u32(5)) == raze::u32(0));
    static_assert(math::abs[math::saturated](raze::i64(INT64_MIN)) == raze::i64(INT64_MAX));
    static_assert(vx::bit_shl[vx::saturated](raze::u8(100), 2u) == raze::u8(255));
    static_assert(vx::bit_shl[vx::saturated](raze::i8(-100), 1u) == raze::i8(-128));
    static_assert(math::fma[math::saturated](raze::u8(20), raze::u8(20), raze::u8(10)) == raze::u8(255));
    static_assert(math::fms[math::saturated](raze::u8(3), raze::u8(4), raze::u8(20)) == raze::u8(0));
    RTTS_EXPECT(true);
};

RAZE_TEST_NAMESPACE_END

