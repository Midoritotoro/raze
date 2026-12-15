#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <cstdint>
#include <type_traits>
#include <utility>

RAZE_TEST_NAMESPACE_BEGIN

namespace {

template <class V, std::size_t... Is>
consteval bool constructible_with_n_lanes(std::index_sequence<Is...>) {
    return std::constructible_from<V, decltype((void(Is), std::declval<typename V::value_type>()))...>;
}

template <class V, std::size_t K>
constexpr bool can_brace_construct_n_v = constructible_with_n_lanes<V>(std::make_index_sequence<K>{});

} // namespace

RTTS_CASE_TPL("raze::vx::simd brace init & triviality", rtts::simd::all_simd_infos)
<class Simd> (rtts::type<Simd>) {
    using V = typename Simd::type;
    using T = typename V::value_type;
    constexpr std::size_t N = static_cast<std::size_t>(V::size());

    static_assert(std::is_trivial_v<V>);
    static_assert(std::is_trivially_copyable_v<V>);
    static_assert(std::is_trivially_default_constructible_v<V>);
    static_assert(std::is_trivially_copy_constructible_v<V>);
    static_assert(std::is_trivially_move_constructible_v<V>);
    static_assert(std::is_trivially_destructible_v<V>);

    // 1-argument broadcast still works as before
    const V vb{T(42)};
    RTTS_ALL_VALIDATE_VECTOR(vb, [&](auto) { return T(42); });

    // Too many lane initializers are rejected
    static_assert(!can_brace_construct_n_v<V, N + 1>);

    if constexpr (N >= 2) {
        [&]<std::size_t... Is>(std::index_sequence<Is...>) {
            const V direct{ T(Is + 1)... };
            const V copy_init = { T(Is + 1)... };

            RTTS_ALL_VALIDATE_VECTOR(direct, [&](auto i) { return T(i + 1); });
            RTTS_ALL_VALIDATE_VECTOR(copy_init, [&](auto i) { return T(i + 1); });
        }(std::make_index_sequence<N>{});

        const V partial{ T(7), T(11) };
        RTTS_ALL_VALIDATE_VECTOR(partial, [&](auto i) {
            if (i == 0) return T(7);
            if (i == 1) return T(11);
            return T(0);
        });
    }
};

RTTS_CASE("raze::vx::simd brace init fixed_abi edge cases") {
    using V4i = raze::vx::simd<int, raze::vx::fixed_abi<4>>;
    using V4f = raze::vx::simd<float, raze::vx::fixed_abi<4>>;
    using V4u8 = raze::vx::simd<std::uint8_t, raze::vx::fixed_abi<4>>;
    using V5i = raze::vx::simd<int, raze::vx::fixed_abi<5>>;
    using V8i = raze::vx::simd<int, raze::vx::fixed_abi<8>>;
    using V1i = raze::vx::simd<int, raze::vx::fixed_abi<1>>;

    static_assert(std::is_trivial_v<V4i>);
    static_assert(std::is_trivial_v<V4f>);
    static_assert(std::is_trivial_v<V4u8>);
    static_assert(std::is_trivial_v<V5i>);
    static_assert(std::is_trivial_v<V8i>);
    static_assert(std::is_trivial_v<V1i>);

    static_assert(!std::constructible_from<V4i, int, int, int, int, int>);
    static_assert(!std::constructible_from<V1i, int, int>);

    // Direct and copy list initialization
    const V4i d{1, 2, 3, 4};
    const V4i c = {10, 20, 30, 40};
    for (int i = 0; i < 4; ++i) {
        RTTS_EXPECT(d[i] == i + 1);
        RTTS_EXPECT(c[i] == (i + 1) * 10);
    }

    // Partial list initialization zero-fills remaining lanes
    const V4i p{5, 6};
    RTTS_EXPECT(p[0] == 5);
    RTTS_EXPECT(p[1] == 6);
    RTTS_EXPECT(p[2] == 0);
    RTTS_EXPECT(p[3] == 0);

    // Runtime values
    volatile int r0 = 7, r1 = 8, r2 = 9, r3 = 10;
    const V4i rt{r0, r1, r2, r3};
    RTTS_EXPECT(rt[0] == 7 && rt[1] == 8 && rt[2] == 9 && rt[3] == 10);

    // Implicit conversion of non-narrowing / convertible arithmetic arguments
    const V4f vf{1, 2, 3, 4};
    const V4u8 vu{1, 2, 3, 4};
    for (int i = 0; i < 4; ++i) {
        RTTS_EXPECT(vf[i] == static_cast<float>(i + 1));
        RTTS_EXPECT(vu[i] == static_cast<std::uint8_t>(i + 1));
    }

    // Multi-chunk & non-power-of-two ABIs
    const V5i v5{1, 2, 3, 4, 5};
    const V5i v5p{9, 8};
    const V8i v8{1, 2, 3, 4, 5, 6, 7, 8};
    const V1i v1{42};
    for (int i = 0; i < 5; ++i) RTTS_EXPECT(v5[i] == i + 1);
    RTTS_EXPECT(v5p[0] == 9 && v5p[1] == 8 && v5p[2] == 0 && v5p[3] == 0 && v5p[4] == 0);
    for (int i = 0; i < 8; ++i) RTTS_EXPECT(v8[i] == i + 1);
    RTTS_EXPECT(v1[0] == 42);
};

RAZE_TEST_NAMESPACE_END

