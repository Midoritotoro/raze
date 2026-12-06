#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_COMPARE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_COMPARE_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <cmath>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
struct cpu_cmp_result {
    static constexpr u32 sve_bits = has_sve<ISA>
        ? (arch::arm_sve_width_of(ISA) != 0 ? arch::arm_sve_width_of(ISA) : target_sve_bits())
        : 0;
    using type = std::conditional_t<arithmetic_type<V>, bool,
        traits::deduce_simd_vector_type<typename IntegerForSizeof<T>::Unsigned, sizeof(V) * 8, sve_bits>>;
};

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
using cpu_cmp_result_t = typename cpu_cmp_result<ISA, T, V>::type;

template <std::floating_point T>
raze_nodiscard raze_always_inline auto cpu_fp_abs_bits(T x) noexcept {
    if constexpr (sizeof(T) == 8) return math::bit_cast<u64>(x) & 0x7FFFFFFFFFFFFFFFull;
    else return math::bit_cast<u32>(x) & 0x7FFFFFFFu;
}

template <std::floating_point T>
raze_nodiscard raze_always_inline auto cpu_fp_exp_mask() noexcept {
    if constexpr (sizeof(T) == 8) return u64(0x7FF0000000000000ull);
    else return u32(0x7F800000u);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline auto cpu_unary_cmp(V x, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    using Res = cpu_cmp_result_t<ISA, T, V>;
    const auto ax = cpu_unpack<T>(x);

    if constexpr (intrin_type<Res>) {
        using U = typename IntegerForSizeof<T>::Unsigned;
        std::array<U, N> lanes{};
        for (sizetype i = 0; i < N; ++i)
            lanes[i] = fn(ax[i]) ? U(~U(0)) : U(0);
        return cpu_pack<Res>(lanes);
    }
    else {
        u64 bits = 0;
        for (sizetype i = 0; i < N; ++i)
            if (fn(ax[i]))
                bits |= (u64(1) << i);
        return cpu_pack_mask<Res, T, N>(bits);
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline auto cpu_unary_cmp(V x, M mask, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    using Res = cpu_cmp_result_t<ISA, T, V>;
    const auto ax = cpu_unpack<T>(x);

    if constexpr (intrin_type<Res>) {
        using U = typename IntegerForSizeof<T>::Unsigned;
        std::array<U, N> lanes{};
        if constexpr (intrin_type<M>) {
            const auto am = cpu_unpack<U>(mask);
            for (sizetype i = 0; i < N; ++i)
                lanes[i] = (((am[i] >> (sizeof(U) * 8 - 1)) != 0) && fn(ax[i])) ? U(~U(0)) : U(0);
        }
        else {
            const u64 mbits = cpu_unpack_mask<T, N>(mask);
            for (sizetype i = 0; i < N; ++i)
                lanes[i] = (((mbits >> i) & 1ull) && fn(ax[i])) ? U(~U(0)) : U(0);
        }
        return cpu_pack<Res>(lanes);
    }
    else {
        const u64 mbits = cpu_unpack_mask<T, N>(mask);
        u64 bits = 0;
        for (sizetype i = 0; i < N; ++i)
            if (((mbits >> i) & 1ull) && fn(ax[i]))
                bits |= (u64(1) << i);
        return cpu_pack_mask<Res, T, N>(bits);
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Fn>
raze_nodiscard raze_always_inline auto cpu_binary_cmp(V x, V y, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    using Res = cpu_cmp_result_t<ISA, T, V>;
    const auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);

    if constexpr (intrin_type<Res>) {
        using U = typename IntegerForSizeof<T>::Unsigned;
        std::array<U, N> lanes{};
        for (sizetype i = 0; i < N; ++i)
            lanes[i] = fn(ax[i], ay[i]) ? U(~U(0)) : U(0);
        return cpu_pack<Res>(lanes);
    }
    else {
        u64 bits = 0;
        for (sizetype i = 0; i < N; ++i)
            if (fn(ax[i], ay[i]))
                bits |= (u64(1) << i);
        return cpu_pack_mask<Res, T, N>(bits);
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M, class Fn>
raze_nodiscard raze_always_inline auto cpu_binary_cmp(V x, V y, M mask, Fn fn) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    using Res = cpu_cmp_result_t<ISA, T, V>;
    const auto ax = cpu_unpack<T>(x);
    const auto ay = cpu_unpack<T>(y);

    if constexpr (intrin_type<Res>) {
        using U = typename IntegerForSizeof<T>::Unsigned;
        std::array<U, N> lanes{};
        if constexpr (intrin_type<M>) {
            const auto am = cpu_unpack<U>(mask);
            for (sizetype i = 0; i < N; ++i)
                lanes[i] = (((am[i] >> (sizeof(U) * 8 - 1)) != 0) && fn(ax[i], ay[i])) ? U(~U(0)) : U(0);
        }
        else {
            const u64 mbits = cpu_unpack_mask<T, N>(mask);
            for (sizetype i = 0; i < N; ++i)
                lanes[i] = (((mbits >> i) & 1ull) && fn(ax[i], ay[i])) ? U(~U(0)) : U(0);
        }
        return cpu_pack<Res>(lanes);
    }
    else {
        const u64 mbits = cpu_unpack_mask<T, N>(mask);
        u64 bits = 0;
        for (sizetype i = 0; i < N; ++i)
            if (((mbits >> i) & 1ull) && fn(ax[i], ay[i]))
                bits |= (u64(1) << i);
        return cpu_pack_mask<Res, T, N>(bits);
    }
}

#define RAZE_CPU_BINARY_CMP(NAME, EXPR)                                                                      \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>                                     \
raze_nodiscard raze_always_inline auto NAME(cpu_tag, V x, V y) noexcept {                                    \
    return cpu_binary_cmp<ISA, T>(x, y, [] (T a, T b) raze_always_inline_lambda { return EXPR; });           \
}                                                                                                            \
template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>                    \
raze_nodiscard raze_always_inline auto NAME(cpu_tag, V x, V y, M mask) noexcept {                            \
    return cpu_binary_cmp<ISA, T>(x, y, mask, [] (T a, T b) raze_always_inline_lambda { return EXPR; });     \
}

#define RAZE_CPU_UNARY_FP_CMP(NAME, EXPR)                                                                    \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>                                 \
raze_nodiscard raze_always_inline auto NAME(cpu_tag, V x) noexcept {                                         \
    return cpu_unary_cmp<ISA, T>(x, [] (T a) raze_always_inline_lambda { return EXPR; });                    \
}                                                                                                            \
template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>                \
raze_nodiscard raze_always_inline auto NAME(cpu_tag, V x, M mask) noexcept {                                 \
    return cpu_unary_cmp<ISA, T>(x, mask, [] (T a) raze_always_inline_lambda { return EXPR; });              \
}

RAZE_CPU_BINARY_CMP(equal_, a == b)
RAZE_CPU_BINARY_CMP(not_equal_, a != b)
RAZE_CPU_BINARY_CMP(less_, a < b)
RAZE_CPU_BINARY_CMP(less_equal_, a <= b)
RAZE_CPU_BINARY_CMP(greater_, a > b)
RAZE_CPU_BINARY_CMP(greater_equal_, a >= b)

RAZE_CPU_UNARY_FP_CMP(is_nan_, cpu_fp_abs_bits(a) > cpu_fp_exp_mask<T>())
RAZE_CPU_UNARY_FP_CMP(is_inf_, cpu_fp_abs_bits(a) == cpu_fp_exp_mask<T>())
RAZE_CPU_UNARY_FP_CMP(is_finite_, cpu_fp_abs_bits(a) < cpu_fp_exp_mask<T>())
RAZE_CPU_UNARY_FP_CMP(is_not_finite_, cpu_fp_abs_bits(a) >= cpu_fp_exp_mask<T>())
RAZE_CPU_UNARY_FP_CMP(is_normal_, ((cpu_fp_abs_bits(a) & cpu_fp_exp_mask<T>()) != 0) && ((cpu_fp_abs_bits(a) & cpu_fp_exp_mask<T>()) != cpu_fp_exp_mask<T>()))
RAZE_CPU_UNARY_FP_CMP(is_subnormal_, (cpu_fp_abs_bits(a) != 0) && ((cpu_fp_abs_bits(a) & cpu_fp_exp_mask<T>()) == 0))
RAZE_CPU_UNARY_FP_CMP(is_zero_, cpu_fp_abs_bits(a) == 0)
RAZE_CPU_UNARY_FP_CMP(signbit_, [] (T v) raze_always_inline_lambda {
    if constexpr (sizeof(T) == 8) return (math::bit_cast<u64>(v) >> 63) != 0ull;
    else return (math::bit_cast<u32>(v) >> 31) != 0u;
}(a))

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto is_unordered_(cpu_tag, V x, V y) noexcept {
    return cpu_binary_cmp<ISA, T>(x, y, [] (T a, T b) raze_always_inline_lambda {
        return cpu_fp_abs_bits(a) > cpu_fp_exp_mask<T>() || cpu_fp_abs_bits(b) > cpu_fp_exp_mask<T>();
    });
}

template <arch::ISA ISA, std::floating_point T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline auto is_unordered_(cpu_tag, V x, V y, M mask) noexcept {
    return cpu_binary_cmp<ISA, T>(x, y, mask, [] (T a, T b) raze_always_inline_lambda {
        return cpu_fp_abs_bits(a) > cpu_fp_exp_mask<T>() || cpu_fp_abs_bits(b) > cpu_fp_exp_mask<T>();
    });
}

#undef RAZE_CPU_BINARY_CMP
#undef RAZE_CPU_UNARY_FP_CMP

__RAZE_VX_NAMESPACE_END
#endif
