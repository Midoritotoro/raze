#include <tests/rts/rts.h>
#include <raze/vx/Algorithm.h>
#include <raze/vx/DynamicSimd.h>
#include <array>
#include <cstdint>
#include <iomanip>
#include <sstream>
#include <string>
#include <type_traits>
#include <vector>

namespace {
    using all_types = rtts::types<
        raze::i8, raze::u8,
        raze::i16, raze::u16,
        raze::i32, raze::u32,
        raze::i64, raze::u64,
        raze::f32, raze::f64>;

    template <class T>
    std::string expected_vec(const std::vector<T>& vals) {
        std::ostringstream oss;
        oss << '[';
        for (std::size_t i = 0; i < vals.size(); ++i) {
            if (i > 0) oss << ", ";
            if constexpr (sizeof(T) == 1 && std::integral<T>) oss << +vals[i];
            else oss << vals[i];
        }
        oss << ']';
        return oss.str();
    }

    std::string expected_mask(const std::vector<bool>& vals, bool alpha) {
        std::ostringstream oss;
        if (alpha) oss << std::boolalpha;
        oss << '[';
        for (std::size_t i = 0; i < vals.size(); ++i) {
            if (i > 0) oss << ", ";
            oss << vals[i];
        }
        oss << ']';
        return oss.str();
    }
}

RTTS_CASE("raze::vx stream output triviality") {
    static_assert(std::is_trivial_v<raze::vx::simd<int, raze::vx::fixed_abi<4>>>);
    static_assert(std::is_trivial_v<raze::vx::simd<int, raze::vx::fixed_abi<5>>>);
    static_assert(std::is_trivial_v<raze::vx::simd<raze::i8, raze::vx::fixed_abi<4>>>);
    RTTS_EXPECT(std::is_trivial_v<raze::vx::dsimd<int>>);
};

RTTS_CASE_TPL("raze::vx::simd and simd_mask stream output", all_types)
<class T>(rtts::type<T>) {
    namespace vx = raze::vx;

    {
        using V4 = vx::simd<T, vx::fixed_abi<4>>;
        using M4 = vx::simd_mask<T, vx::fixed_abi<4>>;
        const V4 v{ T(1), T(2), T(3), T(4) };
        std::ostringstream oss;
        oss << v;
        RTTS_EQUAL(oss.str(), expected_vec<T>({ T(1), T(2), T(3), T(4) }));

        const M4 m = (v > T(2));
        std::ostringstream moss_num, moss_alpha;
        moss_num << m;
        moss_alpha << std::boolalpha << m;
        RTTS_EQUAL(moss_num.str(), expected_mask({ false, false, true, true }, false));
        RTTS_EQUAL(moss_alpha.str(), expected_mask({ false, false, true, true }, true));
    }

    {
        using V5 = vx::simd<T, vx::fixed_abi<5>>;
        using M5 = vx::simd_mask<T, vx::fixed_abi<5>>;
        const V5 v{ T(1), T(2), T(3), T(4), T(5) };
        std::ostringstream oss;
        oss << v;
        RTTS_EQUAL(oss.str(), expected_vec<T>({ T(1), T(2), T(3), T(4), T(5) }));

        const M5 m = (v != T(3));
        std::ostringstream moss;
        moss << std::boolalpha << m;
        RTTS_EQUAL(moss.str(), expected_mask({ true, true, false, true, true }, true));
    }

    {
        using DV = vx::dsimd<T>;
        constexpr auto lanes = vx::size<DV>();
        std::vector<T> data(static_cast<std::size_t>(lanes));
        std::vector<bool> mdata(static_cast<std::size_t>(lanes));
        for (std::size_t i = 0; i < data.size(); ++i) {
            data[i] = static_cast<T>(i % 7);
            mdata[i] = (data[i] > T(2));
        }
        const DV dv = vx::load<DV>(data.data());
        std::ostringstream oss;
        oss << dv;
        RTTS_EQUAL(oss.str(), expected_vec(data));

        const auto dm = (dv > T(2));
        std::ostringstream moss;
        moss << std::boolalpha << dm;
        RTTS_EQUAL(moss.str(), expected_mask(mdata, true));
    }

    {
        using CDV = vx::capped_dsimd<T, 16>;
        using CDM = vx::capped_dmask<T, 16>;
        constexpr auto lanes = vx::size<CDV>();
        std::vector<T> data(static_cast<std::size_t>(lanes), T(7));
        std::vector<bool> mdata(static_cast<std::size_t>(lanes), true);
        const CDV v = vx::broadcast<CDV>(T(7));
        const CDM m = (v == T(7));
        std::ostringstream oss, moss;
        oss << v;
        moss << std::boolalpha << m;
        RTTS_EQUAL(oss.str(), expected_vec(data));
        RTTS_EQUAL(moss.str(), expected_mask(mdata, true));
    }
};

RTTS_CASE("raze::vx stream output numeric bytes, manipulators, and wide streams") {
    namespace vx = raze::vx;

    const vx::simd<raze::i8, vx::fixed_abi<4>> s8{ raze::i8(-5), raze::i8(0), raze::i8(42), raze::i8(127) };
    const vx::simd<raze::u8, vx::fixed_abi<4>> u8{ raze::u8(0), raze::u8(1), raze::u8(128), raze::u8(255) };
    std::ostringstream oss_s8, oss_u8;
    oss_s8 << s8;
    oss_u8 << u8;
    RTTS_EQUAL(oss_s8.str(), std::string("[-5, 0, 42, 127]"));
    RTTS_EQUAL(oss_u8.str(), std::string("[0, 1, 128, 255]"));

    const vx::simd<raze::u32, vx::fixed_abi<4>> hx{ 0xAu, 0x10u, 0xFFu, 0u };
    std::ostringstream oss_hex;
    oss_hex << std::hex << hx;
    RTTS_EQUAL(oss_hex.str(), std::string("[a, 10, ff, 0]"));

    const vx::simd<float, vx::fixed_abi<4>> fp{ 1.25f, -2.5f, 0.0f, 3.75f };
    std::ostringstream oss_fp;
    oss_fp << std::fixed << std::setprecision(2) << fp;
    RTTS_EQUAL(oss_fp.str(), std::string("[1.25, -2.50, 0.00, 3.75]"));

    const vx::simd<int, vx::fixed_abi<4>> vi{ 1, 2, 3, 4 };
    const vx::simd_mask<int, vx::fixed_abi<4>> mi = (vi == 1) || (vi == 3);
    std::wostringstream woss_v, woss_m;
    woss_v << vi;
    woss_m << std::boolalpha << mi;
    RTTS_EXPECT(woss_v.str() == L"[1, 2, 3, 4]");
    RTTS_EXPECT(woss_m.str() == L"[true, false, true, false]");
};

