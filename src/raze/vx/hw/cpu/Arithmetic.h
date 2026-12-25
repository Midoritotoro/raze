#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_ARITHMETIC_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_ARITHMETIC_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/cpu/Merge.h>
#include <cmath>
#include <limits>
#include <type_traits>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline V cpu_unary_arith(V x, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto arr = cpu_unpack<T>(x);

    for (sizetype i = 0; i < N; ++i)
        arr[i] = fn(arr[i]);

    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_unary_arith(V x, M mask, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    auto arr = cpu_unpack<T>(x);

    for (sizetype i = 0; i < N; ++i)
        arr[i] = ((bits >> i) & 1ull) ? fn(arr[i]) : T(0);

    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_unary_arith(V x, M mask, V src, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    const auto ax = cpu_unpack<T>(x);
    auto asrc = cpu_unpack<T>(src);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            asrc[i] = fn(ax[i]);

    return cpu_pack<V>(asrc);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline V cpu_binary_arith(V x, V y, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = fn(ax[i], ay[i]);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_binary_arith(V x, V y, M mask, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = ((bits >> i) & 1ull) ? fn(ax[i], ay[i]) : T(0);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_binary_arith(V x, V y, M mask, V src, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);
    auto asrc = cpu_unpack<T>(src);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            asrc[i] = fn(ax[i], ay[i]);

    return cpu_pack<V>(asrc);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline V cpu_ternary_arith(V x, V y, V z, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);
    const auto az = cpu_unpack<T>(z);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = fn(ax[i], ay[i], az[i]);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_ternary_arith(V x, V y, V z, M mask, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);
    const auto az = cpu_unpack<T>(z);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = ((bits >> i) & 1ull) ? fn(ax[i], ay[i], az[i]) : T(0);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_ternary_arith(V x, V y, V z, M mask, V src, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);
    const auto az = cpu_unpack<T>(z);
    auto asrc = cpu_unpack<T>(src);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            asrc[i] = fn(ax[i], ay[i], az[i]);

    return cpu_pack<V>(asrc);
}

template <arithmetic_type T>
struct cpu_scalar_ops {
    static raze_always_inline constexpr T add(T a, T b) noexcept {
        if constexpr (std::is_integral_v<T>) {
            using U = std::make_unsigned_t<T>;
            return static_cast<T>(static_cast<U>(a) + static_cast<U>(b));
        }
        else return a + b;
    }

    static raze_always_inline constexpr T sub(T a, T b) noexcept {
        if constexpr (std::is_integral_v<T>) {
            using U = std::make_unsigned_t<T>;
            return static_cast<T>(static_cast<U>(a) - static_cast<U>(b));
        }
        else return a - b;
    }

    static raze_always_inline constexpr T mul(T a, T b) noexcept {
        if constexpr (std::is_integral_v<T>) {
            using U = std::make_unsigned_t<T>;
            return static_cast<T>(static_cast<U>(a) * static_cast<U>(b));
        }
        else return a * b;
    }

    static raze_always_inline constexpr T div(T a, T b) noexcept {
        if constexpr (std::is_signed_v<T> && std::is_integral_v<T>) {
            if (b == 0) return T(0);
            if (a == std::numeric_limits<T>::min() && b == T(-1)) return a;
        }
        else if constexpr (std::is_unsigned_v<T>) {
            if (b == 0) return T(0);
        }
        return static_cast<T>(a / b);
    }

    static raze_always_inline constexpr T rem(T a, T b) noexcept {
        if (b == 0) return T(0);
        if constexpr (std::is_signed_v<T>) {
            if (a == std::numeric_limits<T>::min() && b == T(-1)) return T(0);
        }
        return static_cast<T>(a % b);
    }

    static raze_always_inline constexpr T neg(T a) noexcept {
        if constexpr (std::is_integral_v<T>) {
            using U = std::make_unsigned_t<T>;
            return static_cast<T>(U(0) - static_cast<U>(a));
        }
        else return -a;
    }

    static raze_always_inline constexpr T abs(T a) noexcept {
        if constexpr (std::is_unsigned_v<T>) return a;
        else if constexpr (std::floating_point<T>) {
            if (std::is_constant_evaluated()) {
                if constexpr (sizeof(T) == 4)
                    return math::bit_cast<T>(math::bit_cast<u32>(a) & 0x7FFFFFFFu);
                else if constexpr (sizeof(T) == 8)
                    return math::bit_cast<T>(math::bit_cast<u64>(a) & 0x7FFFFFFFFFFFFFFFull);
                else
                    return a < T(0) ? -a : a;
            }
            else {
                return std::fabs(a);
            }
        }
        else {
            using U = std::make_unsigned_t<T>;
            return a < 0 ? static_cast<T>(U(0) - static_cast<U>(a)) : a;
        }
    }

    static raze_always_inline constexpr T vmin(T a, T b) noexcept {
        return (a < b) ? a : b;
    }

    static raze_always_inline constexpr T vmax(T a, T b) noexcept {
        return (a > b) ? a : b;
    }

    static raze_always_inline constexpr T fma(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) {
            if (std::is_constant_evaluated()) return a * b + c;
            return std::fma(a, b, c);
        }
        else return add(mul(a, b), c);
    }

    static raze_always_inline constexpr T fms(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) {
            if (std::is_constant_evaluated()) return a * b - c;
            return std::fma(a, b, -c);
        }
        else return sub(mul(a, b), c);
    }

    static raze_always_inline constexpr T fnma(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) {
            if (std::is_constant_evaluated()) return -(a * b) + c;
            return std::fma(-a, b, c);
        }
        else return add(neg(mul(a, b)), c);
    }

    static raze_always_inline constexpr T fnms(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) {
            if (std::is_constant_evaluated()) return -(a * b) - c;
            return std::fma(-a, b, -c);
        }
        else return sub(neg(mul(a, b)), c);
    }

    static raze_always_inline constexpr T add_sat(T a, T b) noexcept {
        if constexpr (std::floating_point<T>) return a + b;
        else if constexpr (std::is_unsigned_v<T>) {
            const T r = static_cast<T>(a + b);
            return r < a ? std::numeric_limits<T>::max() : r;
        }
        else {
            using U = std::make_unsigned_t<T>;
            const T r = static_cast<T>(static_cast<U>(a) + static_cast<U>(b));
            if (((a ^ r) & (b ^ r)) < 0)
                return a < 0 ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
            return r;
        }
    }

    static raze_always_inline constexpr T sub_sat(T a, T b) noexcept {
        if constexpr (std::floating_point<T>) return a - b;
        else if constexpr (std::is_unsigned_v<T>) {
            return a < b ? T(0) : static_cast<T>(a - b);
        }
        else {
            using U = std::make_unsigned_t<T>;
            const T r = static_cast<T>(static_cast<U>(a) - static_cast<U>(b));
            if (((a ^ b) & (a ^ r)) < 0)
                return a < 0 ? std::numeric_limits<T>::min() : std::numeric_limits<T>::max();
            return r;
        }
    }

    static raze_always_inline constexpr T mul_sat(T a, T b) noexcept {
        if constexpr (std::floating_point<T>) return a * b;
        else if constexpr (std::is_unsigned_v<T>) {
            constexpr T hi = std::numeric_limits<T>::max();
            if constexpr (sizeof(T) <= 4) {
                const u64 p = static_cast<u64>(a) * static_cast<u64>(b);
                return p > hi ? hi : static_cast<T>(p);
            }
            else if (a == 0 || b == 0) return T(0);
            else return a > (hi / b) ? hi : static_cast<T>(a * b);
        }
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            if constexpr (sizeof(T) <= 4) {
                const i64 p = static_cast<i64>(a) * static_cast<i64>(b);
                return p > hi ? hi : (p < lo ? lo : static_cast<T>(p));
            }
            else {
#if defined(__SIZEOF_INT128__)
                __extension__ using i128 = __int128;
                const i128 p = static_cast<i128>(a) * static_cast<i128>(b);
                return p > static_cast<i128>(hi) ? hi : (p < static_cast<i128>(lo) ? lo : static_cast<T>(p));
#else
                if (a == 0 || b == 0) return T(0);
                if (a > 0) {
                    if (b > 0) return a > (hi / b) ? hi : static_cast<T>(a * b);
                    return b < (lo / a) ? lo : static_cast<T>(a * b);
                }
                else {
                    if (b > 0) return a < (lo / b) ? lo : static_cast<T>(a * b);
                    return (a == lo || b == lo || a < (hi / b)) ? hi : static_cast<T>(a * b);
                }
#endif
            }
        }
    }

    static raze_always_inline constexpr T div_sat(T a, T b) noexcept {
        if constexpr (std::floating_point<T>) return a / b;
        else if constexpr (std::is_unsigned_v<T>) {
            if (b == 0) return a == 0 ? T(0) : std::numeric_limits<T>::max();
            return static_cast<T>(a / b);
        }
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            if (b == 0) return a > 0 ? hi : (a < 0 ? lo : T(0));
            if (a == lo && b == T(-1)) return hi;
            return static_cast<T>(a / b);
        }
    }

    static raze_always_inline constexpr T neg_sat(T a) noexcept {
        if constexpr (std::floating_point<T>) return -a;
        else if constexpr (std::is_unsigned_v<T>) return T(0);
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            return a == lo ? hi : static_cast<T>(-a);
        }
    }

    static raze_always_inline constexpr T abs_sat(T a) noexcept {
        if constexpr (std::floating_point<T>) return abs(a);
        else if constexpr (std::is_unsigned_v<T>) return a;
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            return a == lo ? hi : (a < 0 ? static_cast<T>(-a) : a);
        }
    }

    static raze_always_inline constexpr T fma_sat(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) return fma(a, b, c);
        else if constexpr (sizeof(T) <= 4) {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            if constexpr (std::is_unsigned_v<T>) {
                const u64 r = static_cast<u64>(a) * static_cast<u64>(b) + static_cast<u64>(c);
                return r > hi ? hi : static_cast<T>(r);
            }
            else {
                const i64 r = static_cast<i64>(a) * static_cast<i64>(b) + static_cast<i64>(c);
                return r > hi ? hi : (r < lo ? lo : static_cast<T>(r));
            }
        }
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
#if defined(__SIZEOF_INT128__)
            if constexpr (std::is_unsigned_v<T>) {
                __extension__ using u128 = unsigned __int128;
                const u128 r = static_cast<u128>(a) * static_cast<u128>(b) + static_cast<u128>(c);
                return r > static_cast<u128>(hi) ? hi : static_cast<T>(r);
            }
            else {
                __extension__ using i128 = __int128;
                const i128 r = static_cast<i128>(a) * static_cast<i128>(b) + static_cast<i128>(c);
                return r > static_cast<i128>(hi) ? hi : (r < static_cast<i128>(lo) ? lo : static_cast<T>(r));
            }
#else
            struct u128_c { u64 lo, hi; };
            auto mul64 = [](u64 x, u64 y) raze_always_inline_lambda -> u128_c {
                const u64 x0 = x & 0xffffffffull, x1 = x >> 32;
                const u64 y0 = y & 0xffffffffull, y1 = y >> 32;
                const u64 p00 = x0 * y0, p01 = x0 * y1, p10 = x1 * y0, p11 = x1 * y1;
                const u64 mid = (p00 >> 32) + (p01 & 0xffffffffull) + (p10 & 0xffffffffull);
                return { (p00 & 0xffffffffull) | (mid << 32), p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32) };
            };
            auto add128 = [](u128_c p, u64 z) raze_always_inline_lambda -> u128_c {
                const u64 lo_r = p.lo + z;
                return { lo_r, p.hi + (lo_r < p.lo ? 1ull : 0ull) };
            };
            auto sub128 = [](u128_c p, u64 z) raze_always_inline_lambda -> u128_c {
                return { p.lo - z, p.hi - (p.lo < z ? 1ull : 0ull) };
            };
            if constexpr (std::is_unsigned_v<T>) {
                const u128_c r = add128(mul64(a, b), c);
                return r.hi != 0 ? hi : r.lo;
            }
            else {
                auto uabs64 = [](i64 v) raze_always_inline_lambda -> u64 { return v < 0 ? (0ull - static_cast<u64>(v)) : static_cast<u64>(v); };
                const bool pneg = (a != 0 && b != 0) && ((a < 0) != (b < 0));
                const bool cneg = c < 0;
                u128_c pm = mul64(uabs64(a), uabs64(b));
                const u64 cm = uabs64(c);
                bool rneg = pneg;
                u128_c rm{};
                if (pneg == cneg) rm = add128(pm, cm);
                else if (pm.hi > 0 || pm.lo >= cm) rm = sub128(pm, cm);
                else { rm = { cm - pm.lo, 0 }; rneg = cneg; }
                constexpr u64 lim_pos = static_cast<u64>(hi);
                constexpr u64 lim_neg = static_cast<u64>(hi) + 1ull;
                if (rneg) return (rm.hi != 0 || rm.lo >= lim_neg) ? lo : static_cast<T>(0ull - rm.lo);
                return (rm.hi != 0 || rm.lo >= lim_pos) ? hi : static_cast<T>(rm.lo);
            }
#endif
        }
    }

    static raze_always_inline constexpr T fms_sat(T a, T b, T c) noexcept {
        if constexpr (std::floating_point<T>) return fms(a, b, c);
        else if constexpr (sizeof(T) <= 4) {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            if constexpr (std::is_unsigned_v<T>) {
                const u64 p = static_cast<u64>(a) * static_cast<u64>(b);
                if (p <= static_cast<u64>(c)) return T(0);
                const u64 r = p - static_cast<u64>(c);
                return r > hi ? hi : static_cast<T>(r);
            }
            else {
                const i64 r = static_cast<i64>(a) * static_cast<i64>(b) - static_cast<i64>(c);
                return r > hi ? hi : (r < lo ? lo : static_cast<T>(r));
            }
        }
        else {
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
#if defined(__SIZEOF_INT128__)
            if constexpr (std::is_unsigned_v<T>) {
                __extension__ using u128 = unsigned __int128;
                const u128 p = static_cast<u128>(a) * static_cast<u128>(b);
                if (p <= static_cast<u128>(c)) return T(0);
                const u128 r = p - static_cast<u128>(c);
                return r > static_cast<u128>(hi) ? hi : static_cast<T>(r);
            }
            else {
                __extension__ using i128 = __int128;
                const i128 r = static_cast<i128>(a) * static_cast<i128>(b) - static_cast<i128>(c);
                return r > static_cast<i128>(hi) ? hi : (r < static_cast<i128>(lo) ? lo : static_cast<T>(r));
            }
#else
            struct u128_c { u64 lo, hi; };
            auto mul64 = [](u64 x, u64 y) raze_always_inline_lambda -> u128_c {
                const u64 x0 = x & 0xffffffffull, x1 = x >> 32;
                const u64 y0 = y & 0xffffffffull, y1 = y >> 32;
                const u64 p00 = x0 * y0, p01 = x0 * y1, p10 = x1 * y0, p11 = x1 * y1;
                const u64 mid = (p00 >> 32) + (p01 & 0xffffffffull) + (p10 & 0xffffffffull);
                return { (p00 & 0xffffffffull) | (mid << 32), p11 + (p01 >> 32) + (p10 >> 32) + (mid >> 32) };
            };
            auto add128 = [](u128_c p, u64 z) raze_always_inline_lambda -> u128_c {
                const u64 lo_r = p.lo + z;
                return { lo_r, p.hi + (lo_r < p.lo ? 1ull : 0ull) };
            };
            auto sub128 = [](u128_c p, u64 z) raze_always_inline_lambda -> u128_c {
                return { p.lo - z, p.hi - (p.lo < z ? 1ull : 0ull) };
            };
            if constexpr (std::is_unsigned_v<T>) {
                const u128_c p = mul64(a, b);
                if (p.hi == 0 && p.lo <= c) return T(0);
                const u128_c r = sub128(p, c);
                return r.hi != 0 ? hi : r.lo;
            }
            else {
                auto uabs64 = [](i64 v) raze_always_inline_lambda -> u64 { return v < 0 ? (0ull - static_cast<u64>(v)) : static_cast<u64>(v); };
                const bool pneg = (a != 0 && b != 0) && ((a < 0) != (b < 0));
                const bool cneg = c > 0; // subtracting c == adding (-c)
                u128_c pm = mul64(uabs64(a), uabs64(b));
                const u64 cm = uabs64(c);
                bool rneg = pneg;
                u128_c rm{};
                if (pneg == cneg) rm = add128(pm, cm);
                else if (pm.hi > 0 || pm.lo >= cm) rm = sub128(pm, cm);
                else { rm = { cm - pm.lo, 0 }; rneg = cneg; }
                constexpr u64 lim_pos = static_cast<u64>(hi);
                constexpr u64 lim_neg = static_cast<u64>(hi) + 1ull;
                if (rneg) return (rm.hi != 0 || rm.lo >= lim_neg) ? lo : static_cast<T>(0ull - rm.lo);
                return (rm.hi != 0 || rm.lo >= lim_pos) ? hi : static_cast<T>(rm.lo);
            }
#endif
        }
    }
};

#define RAZE_CPU_UNARY_ARITH(NAME, EXPR)                                                                      \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>                                      \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x) noexcept {                                             \
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return EXPR; });                   \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, M mask) noexcept {                                     \
    return cpu_unary_arith<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return EXPR; });             \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, M mask, V src) noexcept {                              \
    return cpu_unary_arith<ISA, T>(x, mask, src, [] (T a) raze_always_inline_lambda { return EXPR; });        \
}

#define RAZE_CPU_BINARY_ARITH(NAME, EXPR)                                                                     \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>                                      \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y) noexcept {                                        \
    return cpu_binary_arith<ISA, T>(x, y, [] (T a, T b) raze_always_inline_lambda { return EXPR; });          \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask) noexcept {                                \
    return cpu_binary_arith<ISA, T>(x, y, mask, [] (T a, T b) raze_always_inline_lambda { return EXPR; });    \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask, V src) noexcept {                         \
    return cpu_binary_arith<ISA, T>(x, y, mask, src, [] (T a, T b) raze_always_inline_lambda { return EXPR; });\
}

#define RAZE_CPU_TERNARY_ARITH(NAME, EXPR)                                                                        \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>                                          \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z) noexcept {                                       \
    return cpu_ternary_arith<ISA, T>(x, y, z, [] (T a, T b, T c) raze_always_inline_lambda { return EXPR; });     \
}                                                                                                                 \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z, M mask) noexcept {                               \
    return cpu_ternary_arith<ISA, T>(x, y, z, mask, [] (T a, T b, T c) raze_always_inline_lambda { return EXPR; });\
}                                                                                                                 \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                         \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z, M mask, V src) noexcept {                        \
    return cpu_ternary_arith<ISA, T>(x, y, z, mask, src, [] (T a, T b, T c) raze_always_inline_lambda { return EXPR; });\
}

RAZE_CPU_BINARY_ARITH(add_, cpu_scalar_ops<T>::add(a, b))
RAZE_CPU_BINARY_ARITH(sub_, cpu_scalar_ops<T>::sub(a, b))
RAZE_CPU_BINARY_ARITH(mul_, cpu_scalar_ops<T>::mul(a, b))
RAZE_CPU_BINARY_ARITH(div_, cpu_scalar_ops<T>::div(a, b))
RAZE_CPU_BINARY_ARITH(rem_, cpu_scalar_ops<T>::rem(a, b))
RAZE_CPU_BINARY_ARITH(vertical_min_, cpu_scalar_ops<T>::vmin(a, b))
RAZE_CPU_BINARY_ARITH(vertical_max_, cpu_scalar_ops<T>::vmax(a, b))

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V div_(cpu_tag, V x, T y) noexcept {
    return cpu_unary_arith<ISA, T>(x, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_(cpu_tag, V x, T y, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_(cpu_tag, V x, T y, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div(a, y); });
}

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V rem_(cpu_tag, V x, T y) noexcept {
    return cpu_unary_arith<ISA, T>(x, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::rem(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rem_(cpu_tag, V x, T y, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::rem(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rem_(cpu_tag, V x, T y, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::rem(a, y); });
}

RAZE_CPU_UNARY_ARITH(negate_, cpu_scalar_ops<T>::neg(a))
RAZE_CPU_UNARY_ARITH(abs_, cpu_scalar_ops<T>::abs(a))

RAZE_CPU_TERNARY_ARITH(fma_, cpu_scalar_ops<T>::fma(a, b, c))
RAZE_CPU_TERNARY_ARITH(fms_, cpu_scalar_ops<T>::fms(a, b, c))
RAZE_CPU_TERNARY_ARITH(fnma_, cpu_scalar_ops<T>::fnma(a, b, c))
RAZE_CPU_TERNARY_ARITH(fnms_, cpu_scalar_ops<T>::fnms(a, b, c))

RAZE_CPU_BINARY_ARITH(add_sat_, cpu_scalar_ops<T>::add_sat(a, b))
RAZE_CPU_BINARY_ARITH(sub_sat_, cpu_scalar_ops<T>::sub_sat(a, b))
RAZE_CPU_BINARY_ARITH(mul_sat_, cpu_scalar_ops<T>::mul_sat(a, b))
RAZE_CPU_BINARY_ARITH(div_sat_, cpu_scalar_ops<T>::div_sat(a, b))
RAZE_CPU_UNARY_ARITH(negate_sat_, cpu_scalar_ops<T>::neg_sat(a))
RAZE_CPU_UNARY_ARITH(abs_sat_, cpu_scalar_ops<T>::abs_sat(a))
RAZE_CPU_TERNARY_ARITH(fma_sat_, cpu_scalar_ops<T>::fma_sat(a, b, c))
RAZE_CPU_TERNARY_ARITH(fms_sat_, cpu_scalar_ops<T>::fms_sat(a, b, c))

template <arch::ISA ISA, arithmetic_type T, intrin_type V>
raze_nodiscard raze_always_inline V div_sat_(cpu_tag, V x, T y) noexcept {
    return cpu_unary_arith<ISA, T>(x, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(cpu_tag, V x, T y, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, y); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V div_sat_(cpu_tag, V x, T y, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [y] (T a) raze_always_inline_lambda { return cpu_scalar_ops<T>::div_sat(a, y); });
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sqrt_(cpu_tag, V x) noexcept {
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return std::sqrt(a); });
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sqrt_(cpu_tag, V x, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return std::sqrt(a); });
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sqrt_(cpu_tag, V x, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [] (T a) raze_always_inline_lambda { return std::sqrt(a); });
}

template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V rsqrt_(cpu_tag, V x) noexcept {
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / std::sqrt(a)); });
}
template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(cpu_tag, V x, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / std::sqrt(a)); });
}
template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rsqrt_(cpu_tag, V x, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / std::sqrt(a)); });
}

template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V rcp_(cpu_tag, V x) noexcept {
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / a); });
}
template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rcp_(cpu_tag, V x, M mask) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / a); });
}
template <arch::ISA ISA, std::floating_point T, bool Raw = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V rcp_(cpu_tag, V x, M mask, V src) noexcept {
    return cpu_unary_arith<ISA, T>(x, mask, src, [] (T a) raze_always_inline_lambda { return static_cast<T>(T(1) / a); });
}

RAZE_CPU_BINARY_ARITH(copysign_, std::copysign(a, b))
RAZE_CPU_UNARY_ARITH(floor_, std::floor(a))
RAZE_CPU_UNARY_ARITH(ceil_, std::ceil(a))
RAZE_CPU_UNARY_ARITH(trunc_, std::trunc(a))
RAZE_CPU_UNARY_ARITH(round_, std::round(a))
RAZE_CPU_UNARY_ARITH(nearest_, std::nearbyint(a))

#undef RAZE_CPU_UNARY_ARITH
#undef RAZE_CPU_BINARY_ARITH
#undef RAZE_CPU_TERNARY_ARITH

__RAZE_VX_NAMESPACE_END
#endif
