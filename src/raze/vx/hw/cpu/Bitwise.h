#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_BITWISE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_BITWISE_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/cpu/Merge.h>
#include <src/raze/vx/hw/x86/bitwise/emulated/Ternarylogic.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#include <limits>
#include <type_traits>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline V cpu_bitwise_bin(V x, V y, Fn fn) noexcept {
    using U = typename IntegerForSizeof<T>::Unsigned;
    constexpr sizetype N = cpu_lanes_v<U, V>;

    auto ax = cpu_unpack<U>(x);
    const auto ay = cpu_unpack<U>(y);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = fn(ax[i], ay[i]);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_bitwise_bin(V x, V y, M mask, Fn fn) noexcept {
    using U = typename IntegerForSizeof<T>::Unsigned;
    constexpr sizetype N = cpu_lanes_v<U, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    auto ax = cpu_unpack<U>(x);
    const auto ay = cpu_unpack<U>(y);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = ((bits >> i) & 1ull) ? fn(ax[i], ay[i]) : U(0);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline V cpu_bitwise_bin(V x, V y, M mask, V src, Fn fn) noexcept {
    using U = typename IntegerForSizeof<T>::Unsigned;
    constexpr sizetype N = cpu_lanes_v<U, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ax = cpu_unpack<U>(x);
    const auto ay = cpu_unpack<U>(y);
    auto asrc = cpu_unpack<U>(src);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            asrc[i] = fn(ax[i], ay[i]);

    return cpu_pack<V>(asrc);
}

#define RAZE_CPU_BITWISE_BIN(NAME, EXPR)                                                                      \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>                                      \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y) noexcept {                                        \
    using U = typename IntegerForSizeof<T>::Unsigned;                                                         \
    return cpu_bitwise_bin<ISA, T>(x, y, [] (U a, U b) raze_always_inline_lambda { return U(EXPR); });        \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask) noexcept {                                \
    using U = typename IntegerForSizeof<T>::Unsigned;                                                         \
    return cpu_bitwise_bin<ISA, T>(x, y, mask, [] (U a, U b) raze_always_inline_lambda { return U(EXPR); });  \
}                                                                                                             \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                     \
raze_nodiscard raze_always_inline V NAME(cpu_tag, V x, V y, M mask, V src) noexcept {                         \
    using U = typename IntegerForSizeof<T>::Unsigned;                                                         \
    return cpu_bitwise_bin<ISA, T>(x, y, mask, src, [] (U a, U b) raze_always_inline_lambda { return U(EXPR); });\
}

RAZE_CPU_BITWISE_BIN(bit_and_, a & b)
RAZE_CPU_BITWISE_BIN(bit_or_, a | b)
RAZE_CPU_BITWISE_BIN(bit_xor_, a ^ b)
RAZE_CPU_BITWISE_BIN(bit_andnot_, (~a) & b)

#undef RAZE_CPU_BITWISE_BIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V bit_not_(cpu_tag, V x) noexcept {
    using U = typename IntegerForSizeof<T>::Unsigned;
    constexpr sizetype N = cpu_lanes_v<U, V>;
    auto ax = cpu_unpack<U>(x);

    for (sizetype i = 0; i < N; ++i)
        ax[i] = static_cast<U>(~ax[i]);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(cpu_tag, V x, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, bit_not_<ISA, T>(cpu_tag{}, x), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V bit_not_(cpu_tag, V x, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, bit_not_<ISA, T>(cpu_tag{}, x), src, mask);
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline constexpr T cpu_shl_elem(T a, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if (shift >= bits) return T(0);
    using U = typename IntegerForSizeof<T>::Unsigned;
    if constexpr (std::floating_point<T>)
        return math::bit_cast<T>(static_cast<U>(math::bit_cast<U>(a) << shift));
    else
        return static_cast<T>(static_cast<U>(a) << shift);
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline constexpr T cpu_shr_elem(T a, u32 shift) noexcept {
    constexpr u32 bits = sizeof(T) * 8;
    if constexpr (std::is_signed_v<T> && std::is_integral_v<T>) {
        if (shift >= bits) return a < 0 ? T(-1) : T(0);
        return static_cast<T>(a >> shift);
    }
    else {
        if (shift >= bits) return T(0);
        using U = typename IntegerForSizeof<T>::Unsigned;
        if constexpr (std::floating_point<T>)
            return math::bit_cast<T>(static_cast<U>(math::bit_cast<U>(a) >> shift));
        else
            return static_cast<T>(static_cast<U>(a) >> shift);
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V left_shift_(cpu_tag, V x, u32 shift) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    auto ax = cpu_unpack<T>(x);
    for (sizetype i = 0; i < N; ++i)
        ax[i] = cpu_shl_elem(ax[i], shift);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(cpu_tag, V x, u32 shift, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, left_shift_<ISA, T>(cpu_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_(cpu_tag, V x, u32 shift, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, left_shift_<ISA, T>(cpu_tag{}, x, shift), src, mask);
}

template <arithmetic_type T>
raze_nodiscard raze_always_inline constexpr T cpu_shl_sat_elem(T a, u32 shift) noexcept {
    if constexpr (std::floating_point<T>) return cpu_shl_elem(a, shift);
    else {
        constexpr u32 bits = sizeof(T) * 8;
        if (shift == 0) return a;
        if constexpr (std::is_unsigned_v<T>) {
            constexpr T hi = std::numeric_limits<T>::max();
            if (shift >= bits) return a == 0 ? T(0) : hi;
            return a > static_cast<T>(hi >> shift) ? hi : static_cast<T>(a << shift);
        }
        else {
            using U = std::make_unsigned_t<T>;
            constexpr T lo = std::numeric_limits<T>::min();
            constexpr T hi = std::numeric_limits<T>::max();
            if (shift >= bits) return a > 0 ? hi : (a < 0 ? lo : T(0));
            const T max_in = static_cast<T>(hi >> shift);
            const T min_in = static_cast<T>(-max_in - T(1));
            if (a > max_in) return hi;
            if (a < min_in) return lo;
            return static_cast<T>(static_cast<U>(a) << shift);
        }
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V left_shift_sat_(cpu_tag, V x, u32 shift) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    auto ax = cpu_unpack<T>(x);
    for (sizetype i = 0; i < N; ++i)
        ax[i] = cpu_shl_sat_elem(ax[i], shift);
    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(cpu_tag, V x, u32 shift, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, left_shift_sat_<ISA, T>(cpu_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V left_shift_sat_(cpu_tag, V x, u32 shift, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, left_shift_sat_<ISA, T>(cpu_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V right_shift_(cpu_tag, V x, u32 shift) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    auto ax = cpu_unpack<T>(x);
    for (sizetype i = 0; i < N; ++i)
        ax[i] = cpu_shr_elem(ax[i], shift);

    return cpu_pack<V>(ax);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(cpu_tag, V x, u32 shift, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, right_shift_<ISA, T>(cpu_tag{}, x, shift), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V right_shift_(cpu_tag, V x, u32 shift, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, right_shift_<ISA, T>(cpu_tag{}, x, shift), src, mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, u8 Op>
raze_nodiscard raze_always_inline V ternarylogic_(cpu_tag, V x, V y, V z, std::integral_constant<u8, Op> op) noexcept {
    return ternarylogic_emulated_(x, y, z, op,
        [] (auto a, auto b) raze_always_inline_lambda { return bit_or_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return bit_xor_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return bit_and_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a, auto b) raze_always_inline_lambda { return bit_andnot_<ISA, T>(cpu_tag{}, a, b); },
        [] (auto a) raze_always_inline_lambda { return bit_not_<ISA, T>(cpu_tag{}, a); },
        [] () raze_always_inline_lambda { return zero_<ISA, V, T>(cpu_tag{}); });
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, u8 Op, raw_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(cpu_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask) noexcept {
    return select_<ISA, T>(cpu_tag{}, ternarylogic_<ISA, T>(cpu_tag{}, x, y, z, op), mask);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, u8 Op, raw_mask_type M>
raze_nodiscard raze_always_inline V ternarylogic_(cpu_tag, V x, V y, V z, std::integral_constant<u8, Op> op, M mask, V src) noexcept {
    return select_<ISA, T>(cpu_tag{}, ternarylogic_<ISA, T>(cpu_tag{}, x, y, z, op), src, mask);
}

__RAZE_VX_NAMESPACE_END
#endif
