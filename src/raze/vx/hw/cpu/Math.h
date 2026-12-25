#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MATH_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MATH_H_
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <climits>
#include <cmath>
#include <limits>
#include <numbers>
#include <numeric>
#include <utility>

__RAZE_VX_NAMESPACE_BEGIN

template <std::floating_point T>
using math_int_t = std::conditional_t<sizeof(T) == 4, i32, i64>;

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_cot(T x) noexcept {
    if (!std::isfinite(x)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(0)) return std::copysign(std::numeric_limits<T>::infinity(), x);
    return std::cos(x) / std::sin(x);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_exp10(T x) noexcept {
    if (x != x) return x;
    if (x == -std::numeric_limits<T>::infinity()) return T(0);
    if (x == std::numeric_limits<T>::infinity()) return x;
    return std::pow(T(10), x);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_sinc_pi(T x) noexcept {
    if (x != x) return x;
    if (std::isinf(x)) return T(0);
    const T a = std::fabs(x);
    if (a < (sizeof(T) == 4 ? T(1e-3f) : T(1e-4))) {
        const T x2 = x * x;
        return T(1) - x2 * (T(1) / T(6) - x2 * (T(1) / T(120)));
    }
    return std::sin(x) / x;
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_sinpi(T x) noexcept {
    if (!std::isfinite(x)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(0)) return x;
    const T ax = std::fabs(x);
    constexpr T int_lim = sizeof(T) == 4 ? T(0x1.0p23f) : T(0x1.0p52);
    if (ax >= int_lim) return std::copysign(T(0), x);
    const T q = std::nearbyint(ax * T(2));
    const T r = ax - T(0.5) * q;
    const long long qi = static_cast<long long>(q) & 3LL;
    const T pr = r * std::numbers::pi_v<T>;
    T res = (qi == 0) ? std::sin(pr) : (qi == 1) ? std::cos(pr) : (qi == 2) ? -std::sin(pr) : -std::cos(pr);
    if (res == T(0)) res = T(0);
    return std::copysign(res, x);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_cospi(T x) noexcept {
    if (!std::isfinite(x)) return std::numeric_limits<T>::quiet_NaN();
    const T ax = std::fabs(x);
    constexpr T even_lim = sizeof(T) == 4 ? T(0x1.0p24f) : T(0x1.0p53);
    constexpr T int_lim = sizeof(T) == 4 ? T(0x1.0p23f) : T(0x1.0p52);
    if (ax >= even_lim) return T(1);
    if (ax >= int_lim) return (math::bit_cast<std::conditional_t<sizeof(T) == 4, u32, u64>>(ax) & 1) ? T(-1) : T(1);
    const T q = std::nearbyint(ax * T(2));
    const T r = ax - T(0.5) * q;
    const long long qi = (static_cast<long long>(q) + 1LL) & 3LL;
    const T pr = r * std::numbers::pi_v<T>;
    T res = (qi == 0) ? std::sin(pr) : (qi == 1) ? std::cos(pr) : (qi == 2) ? -std::sin(pr) : -std::cos(pr);
    return (res == T(0)) ? T(0) : res;
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_tanpi(T x) noexcept {
    if (!std::isfinite(x)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(0)) return x;
    const T s = cpu_scalar_sinpi(x);
    const T c = cpu_scalar_cospi(x);
    if (c == T(0)) return std::copysign(std::numeric_limits<T>::infinity(), s);
    return s / c;
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_sinc(T x) noexcept {
    if (x != x) return x;
    if (std::isinf(x)) return T(0);
    const T a = std::fabs(x);
    if (a < (sizeof(T) == 4 ? T(1e-3f) : T(1e-4))) {
        constexpr T pi2_6 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 6.0L);
        constexpr T pi4_120 = static_cast<T>(std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> * std::numbers::pi_v<long double> / 120.0L);
        const T x2 = x * x;
        return T(1) - x2 * (pi2_6 - x2 * pi4_120);
    }
    return cpu_scalar_sinpi(x) / (std::numbers::pi_v<T> * x);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline constexpr T cpu_scalar_deg2rad(T x) noexcept {
    return x * static_cast<T>(std::numbers::pi_v<long double> / 180.0L);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline constexpr T cpu_scalar_rad2deg(T x) noexcept {
    return x * static_cast<T>(180.0L / std::numbers::pi_v<long double>);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_fract(T x) noexcept {
    if (!std::isfinite(x)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(0)) return T(0);
    return x - std::floor(x);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_powm1(T x, T y) noexcept {
    if (x != x || y != y) return std::numeric_limits<T>::quiet_NaN();
    if (y == T(0)) return T(0);
    if (x > T(0) && std::isfinite(x) && std::isfinite(y)) {
        const T t = y * std::log(x);
        if (std::fabs(t) < T(0.5)) return std::expm1(t);
    }
    return std::pow(x, y) - T(1);
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_log1pmx(T x) noexcept {
    if (x != x) return x;
    if (x < T(-1)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(-1)) return -std::numeric_limits<T>::infinity();
    if (std::isinf(x)) return -std::numeric_limits<T>::infinity();
    if (x == T(0)) return T(0);
    if (std::fabs(x) <= T(0.35)) {
        const long double xd = static_cast<long double>(x);
        return static_cast<T>(std::log1p(xd) - xd);
    }
    return std::log1p(x) - x;
}

template <std::floating_point T>
raze_nodiscard raze_always_inline T cpu_scalar_sqrt1pm1(T x) noexcept {
    if (x != x) return x;
    if (x < T(-1)) return std::numeric_limits<T>::quiet_NaN();
    if (x == T(0)) return x;
    if (std::isinf(x)) return x;
    if (std::fabs(x) < T(0.75)) return x / (std::sqrt(T(1) + x) + T(1));
    return std::sqrt(T(1) + x) - T(1);
}

template <std::floating_point T, std::integral I>
raze_nodiscard raze_always_inline constexpr T cpu_scalar_ipow(T x, I n) noexcept {
    if (n == 0) return T(1);
    using U = std::make_unsigned_t<I>;
    const bool neg = n < 0;
    U e = neg ? (U(0) - static_cast<U>(n)) : static_cast<U>(n);
    T base = neg ? (T(1) / x) : x;
    T acc = T(1);
    while (e != 0) {
        if (e & 1u) acc *= base;
        e >>= 1u;
        if (e != 0) base *= base;
    }
    return acc;
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline constexpr T cpu_scalar_sign(T x) noexcept {
    if constexpr (std::floating_point<T>) {
        if (x != x) return x;
        if (x == T(0)) return x;
        return x > T(0) ? T(1) : T(-1);
    }
    else if constexpr (std::is_unsigned_v<T>) return x > T(0) ? T(1) : T(0);
    else return static_cast<T>((x > T(0)) - (x < T(0)));
}

#define RAZE_CPU_UNARY_FP_MATH(NAME, EXPR)                                                                    \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>               \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x) noexcept {                                             \
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return static_cast<T>(EXPR); });   \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, M mask) noexcept {                                     \
    return cpu_unary_arith<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return static_cast<T>(EXPR); }); \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, M mask, V src) noexcept {                              \
    return cpu_unary_arith<ISA, T>(x, mask, src, [] (T a) raze_always_inline_lambda { return static_cast<T>(EXPR); }); \
}

#define RAZE_CPU_BINARY_FP_MATH(NAME, EXPR)                                                                   \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>               \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y) noexcept {                                        \
    return cpu_binary_arith<ISA, T>(x, y, [] (T a, T b) raze_always_inline_lambda { return static_cast<T>(EXPR); }); \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask) noexcept {                                \
    return cpu_binary_arith<ISA, T>(x, y, mask, [] (T a, T b) raze_always_inline_lambda { return static_cast<T>(EXPR); }); \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask, V src) noexcept {                         \
    return cpu_binary_arith<ISA, T>(x, y, mask, src, [] (T a, T b) raze_always_inline_lambda { return static_cast<T>(EXPR); }); \
}

#define RAZE_CPU_TERNARY_FP_MATH(NAME, EXPR)                                                                  \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>                                  \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z) noexcept {                                   \
    constexpr sizetype N = cpu_lanes_v<T, V>;                                                                 \
    auto ax = cpu_unpack<T>(x), ay = cpu_unpack<T>(y), az = cpu_unpack<T>(z);                                 \
    for (sizetype i = 0; i < N; ++i) { const T a = ax[i], b = ay[i], c = az[i]; ax[i] = static_cast<T>(EXPR); } \
    return cpu_pack<V>(ax);                                                                                   \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z, M mask) noexcept {                           \
    return select_<ISA, T>(cpu_tag{}, NAME<ISA, T>(cpu_tag{}, x, y, z), mask);                                \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                 \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, V z, M mask, V src) noexcept {                    \
    return select_<ISA, T>(cpu_tag{}, NAME<ISA, T>(cpu_tag{}, x, y, z), src, mask);                           \
}

RAZE_CPU_UNARY_FP_MATH(sin_, std::sin(a))
RAZE_CPU_UNARY_FP_MATH(cos_, std::cos(a))
RAZE_CPU_UNARY_FP_MATH(tan_, std::tan(a))
RAZE_CPU_UNARY_FP_MATH(cot_, cpu_scalar_cot(a))
RAZE_CPU_UNARY_FP_MATH(sinpi_, cpu_scalar_sinpi(a))
RAZE_CPU_UNARY_FP_MATH(cospi_, cpu_scalar_cospi(a))
RAZE_CPU_UNARY_FP_MATH(tanpi_, cpu_scalar_tanpi(a))
RAZE_CPU_UNARY_FP_MATH(sinc_, cpu_scalar_sinc(a))
RAZE_CPU_UNARY_FP_MATH(sinc_pi_, cpu_scalar_sinc_pi(a))
RAZE_CPU_UNARY_FP_MATH(deg2rad_, cpu_scalar_deg2rad(a))
RAZE_CPU_UNARY_FP_MATH(rad2deg_, cpu_scalar_rad2deg(a))
RAZE_CPU_UNARY_FP_MATH(asin_, std::asin(a))
RAZE_CPU_UNARY_FP_MATH(acos_, std::acos(a))
RAZE_CPU_UNARY_FP_MATH(atan_, std::atan(a))
RAZE_CPU_UNARY_FP_MATH(exp_, std::exp(a))
RAZE_CPU_UNARY_FP_MATH(exp2_, std::exp2(a))
RAZE_CPU_UNARY_FP_MATH(exp10_, cpu_scalar_exp10(a))
RAZE_CPU_UNARY_FP_MATH(expm1_, std::expm1(a))
RAZE_CPU_UNARY_FP_MATH(log_, std::log(a))
RAZE_CPU_UNARY_FP_MATH(log2_, std::log2(a))
RAZE_CPU_UNARY_FP_MATH(log10_, std::log10(a))
RAZE_CPU_UNARY_FP_MATH(log1p_, std::log1p(a))
RAZE_CPU_UNARY_FP_MATH(log1pmx_, cpu_scalar_log1pmx(a))
RAZE_CPU_UNARY_FP_MATH(sqrt1pm1_, cpu_scalar_sqrt1pm1(a))
RAZE_CPU_UNARY_FP_MATH(sinh_, std::sinh(a))
RAZE_CPU_UNARY_FP_MATH(cosh_, std::cosh(a))
RAZE_CPU_UNARY_FP_MATH(tanh_, std::tanh(a))
RAZE_CPU_UNARY_FP_MATH(asinh_, std::asinh(a))
RAZE_CPU_UNARY_FP_MATH(acosh_, std::acosh(a))
RAZE_CPU_UNARY_FP_MATH(atanh_, std::atanh(a))
RAZE_CPU_UNARY_FP_MATH(cbrt_, std::cbrt(a))
RAZE_CPU_UNARY_FP_MATH(erf_, std::erf(a))
RAZE_CPU_UNARY_FP_MATH(erfc_, std::erfc(a))
RAZE_CPU_UNARY_FP_MATH(lgamma_, std::lgamma(a))
RAZE_CPU_UNARY_FP_MATH(tgamma_, std::tgamma(a))
RAZE_CPU_UNARY_FP_MATH(logb_, std::logb(a))
RAZE_CPU_UNARY_FP_MATH(fract_, cpu_scalar_fract(a))

RAZE_CPU_BINARY_FP_MATH(atan2_, std::atan2(a, b))
RAZE_CPU_BINARY_FP_MATH(pow_, std::pow(a, b))
RAZE_CPU_BINARY_FP_MATH(powm1_, cpu_scalar_powm1(a, b))
RAZE_CPU_BINARY_FP_MATH(hypot_, std::hypot(a, b))
RAZE_CPU_BINARY_FP_MATH(fmod_, std::fmod(a, b))
RAZE_CPU_BINARY_FP_MATH(remainder_, std::remainder(a, b))
RAZE_CPU_BINARY_FP_MATH(fdim_, std::fdim(a, b))
RAZE_CPU_BINARY_FP_MATH(nextafter_, std::nextafter(a, b))

RAZE_CPU_TERNARY_FP_MATH(hypot_, std::hypot(a, b, c))
RAZE_CPU_TERNARY_FP_MATH(lerp_, std::lerp(a, b, c))

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV>
raze_nodiscard raze_always_inline V ldexp_(cpu_tag, V x, IV n) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    auto an = cpu_unpack<math_int_t<T>>(n);
    for (sizetype i = 0; i < N; ++i) ax[i] = std::ldexp(ax[i], static_cast<int>(std::clamp<math_int_t<T>>(an[i], INT_MIN, INT_MAX)));
    return cpu_pack<V>(ax);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(cpu_tag, V x, IV n, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, ldexp_<ISA, T>(cpu_tag{}, x, n), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ldexp_(cpu_tag, V x, IV n, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, ldexp_<ISA, T>(cpu_tag{}, x, n), src, mask);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV>
raze_nodiscard raze_always_inline V ipow_(cpu_tag, V x, IV n) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    auto an = cpu_unpack<math_int_t<T>>(n);
    for (sizetype i = 0; i < N; ++i) ax[i] = cpu_scalar_ipow(ax[i], an[i]);
    return cpu_pack<V>(ax);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ipow_(cpu_tag, V x, IV n, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, ipow_<ISA, T>(cpu_tag{}, x, n), mask);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV, raw_mask_type M>
raze_nodiscard raze_always_inline V ipow_(cpu_tag, V x, IV n, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, ipow_<ISA, T>(cpu_tag{}, x, n), src, mask);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV>
raze_always_inline void frexp_out_(cpu_tag, V x, V& out_m, IV& out_e) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    std::array<math_int_t<T>, N> ae{};
    for (sizetype i = 0; i < N; ++i) {
        int e = 0;
        ax[i] = std::frexp(ax[i], &e);
        ae[i] = static_cast<math_int_t<T>>(e);
    }
    out_m = cpu_pack<V>(ax);
    out_e = cpu_pack<IV>(ae);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV = V>
raze_nodiscard raze_always_inline std::pair<V, IV> frexp_(cpu_tag, V x) noexcept {
    V m{}; IV e{};
    frexp_out_<ISA, T>(cpu_tag{}, x, m, e);
    return { m, e };
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, intrin_or_arithmetic_type IV = V>
raze_nodiscard raze_always_inline IV ilogb_(cpu_tag, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    std::array<math_int_t<T>, N> ae{};
    for (sizetype i = 0; i < N; ++i) ae[i] = static_cast<math_int_t<T>>(std::ilogb(ax[i]));
    return cpu_pack<IV>(ae);
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_always_inline void modf_out_(cpu_tag, V x, V& out_f, V& out_i) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto af = cpu_unpack<T>(x);
    auto ai = af;
    for (sizetype i = 0; i < N; ++i) af[i] = std::modf(af[i], &ai[i]);
    out_f = cpu_pack<V>(af);
    out_i = cpu_pack<V>(ai);
}
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> modf_(cpu_tag, V x) noexcept {
    V f{}, ip{};
    modf_out_<ISA, T>(cpu_tag{}, x, f, ip);
    return { f, ip };
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V midpoint_(cpu_tag, V x, V y) noexcept {
    return cpu_binary_arith<ISA, T>(x, y, [] (T a, T b) raze_always_inline_lambda { return std::midpoint(a, b); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(cpu_tag, V x, V y, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, midpoint_<ISA, T>(cpu_tag{}, x, y), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V midpoint_(cpu_tag, V x, V y, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, midpoint_<ISA, T>(cpu_tag{}, x, y), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V sign_(cpu_tag, V x) noexcept {
    return cpu_unary_arith<ISA, T>(x, [] (T a) raze_always_inline_lambda { return cpu_scalar_sign(a); });
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sign_(cpu_tag, V x, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, sign_<ISA, T>(cpu_tag{}, x), mask);
}
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V sign_(cpu_tag, V x, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, sign_<ISA, T>(cpu_tag{}, x), src, mask);
}

#define RAZE_CPU_PAIR_TRIG(NAME, SFN, CFN)                                                                    \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>               \
raze_nodiscard raze_always_inline std::pair<V, V> NAME(cpu_tag, V x) noexcept {                               \
    constexpr sizetype N = cpu_lanes_v<T, V>;                                                                 \
    auto as = cpu_unpack<T>(x); auto ac = as;                                                                 \
    for (sizetype i = 0; i < N; ++i) { const T v = as[i]; as[i] = SFN(v); ac[i] = CFN(v); }                   \
    return { cpu_pack<V>(as), cpu_pack<V>(ac) };                                                              \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline std::pair<V, V> NAME(cpu_tag, V x, M mask) noexcept {                       \
    auto [s, c] = NAME<ISA, T, Fast>(cpu_tag{}, x);                                                           \
    return { select_<ISA, T>(cpu_tag{}, s, mask), select_<ISA, T>(cpu_tag{}, c, mask) };                      \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_nodiscard raze_always_inline std::pair<V, V> NAME(cpu_tag, V x, M mask, V ss, V sc) noexcept {           \
    auto [s, c] = NAME<ISA, T, Fast>(cpu_tag{}, x);                                                           \
    return { select_<ISA, T>(cpu_tag{}, s, ss, mask), select_<ISA, T>(cpu_tag{}, c, sc, mask) };              \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>               \
raze_always_inline void NAME##out_(cpu_tag, V x, V& out_s, V& out_c) noexcept {                               \
    auto [s, c] = NAME<ISA, T, Fast>(cpu_tag{}, x); out_s = s; out_c = c;                                     \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_always_inline void NAME##out_(cpu_tag, V x, V& out_s, V& out_c, M mask) noexcept {                       \
    auto [s, c] = NAME<ISA, T, Fast>(cpu_tag{}, x, mask); out_s = s; out_c = c;                               \
}                                                                                                             \
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M> \
raze_always_inline void NAME##out_(cpu_tag, V x, V& out_s, V& out_c, M mask, V ss, V sc) noexcept {           \
    auto [s, c] = NAME<ISA, T, Fast>(cpu_tag{}, x, mask, ss, sc); out_s = s; out_c = c;                       \
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(cpu_tag, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto as = cpu_unpack<T>(x); auto ac = as;
    for (sizetype i = 0; i < N; ++i) { const T v = as[i]; as[i] = std::sin(v); ac[i] = std::cos(v); }
    return { cpu_pack<V>(as), cpu_pack<V>(ac) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(cpu_tag, V x, M mask) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(cpu_tag{}, x);
    return { select_<ISA, T>(cpu_tag{}, s, mask), select_<ISA, T>(cpu_tag{}, c, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincos_(cpu_tag, V x, M mask, V ss, V sc) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(cpu_tag{}, x);
    return { select_<ISA, T>(cpu_tag{}, s, ss, mask), select_<ISA, T>(cpu_tag{}, c, sc, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_always_inline void sincos_out_(cpu_tag, V x, V& out_s, V& out_c) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(cpu_tag{}, x); out_s = s; out_c = c;
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void sincos_out_(cpu_tag, V x, V& out_s, V& out_c, M mask) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(cpu_tag{}, x, mask); out_s = s; out_c = c;
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void sincos_out_(cpu_tag, V x, V& out_s, V& out_c, M mask, V ss, V sc) noexcept {
    auto [s, c] = sincos_<ISA, T, Fast>(cpu_tag{}, x, mask, ss, sc); out_s = s; out_c = c;
}

template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(cpu_tag, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto as = cpu_unpack<T>(x); auto ac = as;
    for (sizetype i = 0; i < N; ++i) { const T v = as[i]; as[i] = cpu_scalar_sinpi(v); ac[i] = cpu_scalar_cospi(v); }
    return { cpu_pack<V>(as), cpu_pack<V>(ac) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(cpu_tag, V x, M mask) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(cpu_tag{}, x);
    return { select_<ISA, T>(cpu_tag{}, s, mask), select_<ISA, T>(cpu_tag{}, c, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline std::pair<V, V> sincospi_(cpu_tag, V x, M mask, V ss, V sc) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(cpu_tag{}, x);
    return { select_<ISA, T>(cpu_tag{}, s, ss, mask), select_<ISA, T>(cpu_tag{}, c, sc, mask) };
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V>
raze_always_inline void sincospi_out_(cpu_tag, V x, V& out_s, V& out_c) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(cpu_tag{}, x); out_s = s; out_c = c;
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void sincospi_out_(cpu_tag, V x, V& out_s, V& out_c, M mask) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(cpu_tag{}, x, mask); out_s = s; out_c = c;
}
template <arch::ISA ISA, std::floating_point T, bool Fast = false, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void sincospi_out_(cpu_tag, V x, V& out_s, V& out_c, M mask, V ss, V sc) noexcept {
    auto [s, c] = sincospi_<ISA, T, Fast>(cpu_tag{}, x, mask, ss, sc); out_s = s; out_c = c;
}

#undef RAZE_CPU_PAIR_TRIG
#undef RAZE_CPU_TERNARY_FP_MATH
#undef RAZE_CPU_UNARY_FP_MATH
#undef RAZE_CPU_BINARY_FP_MATH

__RAZE_VX_NAMESPACE_END
#endif
