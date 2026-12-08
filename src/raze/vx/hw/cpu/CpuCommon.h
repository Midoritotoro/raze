#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CPUCOMMON_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CPUCOMMON_H_
#include <raze/math/BitCast.h>
#include <src/raze/vx/hw/ArchTag.h>
#include <src/raze/vx/hw/Cast.h>
#include <src/raze/traits/IntegralProperties.h>
#include <array>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, intrin_or_arithmetic_type V>
constexpr inline sizetype cpu_lanes_v = arithmetic_type<V> ? 1 : (sizeof(V) / sizeof(T));

template <arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto cpu_unpack(V v) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    std::array<T, N> arr{};
    if constexpr (arithmetic_type<V>) {
        if constexpr (std::is_same_v<T, V>) arr[0] = v;
        else if constexpr (sizeof(T) == sizeof(V)) arr[0] = math::bit_cast<T>(v);
        else arr[0] = static_cast<T>(v);
    }
#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT && RAZE_RVV_FIXED_VLEN
    else if constexpr (is_rvv_intrin_type_v<V>) {
        __riscv_vse8_v_u8m1(reinterpret_cast<u8*>(arr.data()), as<traits::rvv_u8_t>(v), sizeof(V));
    }
#endif
    else {
        std::memcpy(arr.data(), &v, sizeof(V));
    }
    return arr;
}

template <intrin_or_arithmetic_type V, arithmetic_type T, sizetype N>
raze_nodiscard raze_always_inline V cpu_pack(const std::array<T, N>& arr) noexcept {
    if constexpr (arithmetic_type<V>) {
        if constexpr (std::is_same_v<V, T>) return arr[0];
        else if constexpr (sizeof(V) == sizeof(T)) return math::bit_cast<V>(arr[0]);
        else return static_cast<V>(arr[0]);
    }
#if defined(raze_processor_riscv) && RAZE_HAS_RVV_SUPPORT && RAZE_RVV_FIXED_VLEN
    else if constexpr (is_rvv_intrin_type_v<V>) {
        return as<V>(__riscv_vle8_v_u8m1(reinterpret_cast<const u8*>(arr.data()), sizeof(V)));
    }
#endif
    else {
        V v{};
        std::memcpy(&v, arr.data(), sizeof(V));
        return v;
    }
}

template <arithmetic_type T, sizetype N, raw_mask_type M>
raze_nodiscard raze_always_inline u64 cpu_unpack_mask(M mask) noexcept {
    using CleanM = std::remove_cvref_t<M>;
    if constexpr (std::is_same_v<CleanM, bool>) {
        return mask ? 1ull : 0ull;
    }
    else if constexpr (std::is_integral_v<CleanM>) {
        return static_cast<u64>(mask);
    }
    else {
        using U = typename IntegerForSizeof<T>::Unsigned;
        const auto lanes = cpu_unpack<U>(mask);
        u64 bits = 0;
        for (sizetype i = 0; i < N; ++i)
            if ((lanes[i] >> (sizeof(U) * 8 - 1)) != 0)
                bits |= (u64(1) << i);
        return bits;
    }
}

template <raw_mask_type M, arithmetic_type T, sizetype N>
raze_nodiscard raze_always_inline M cpu_pack_mask(u64 bits) noexcept {
    using CleanM = std::remove_cvref_t<M>;
    if constexpr (std::is_same_v<CleanM, bool>) {
        return (bits & 1ull) != 0;
    }
    else if constexpr (std::is_integral_v<CleanM>) {
        return static_cast<CleanM>(bits);
    }
    else {
        using U = typename IntegerForSizeof<T>::Unsigned;
        std::array<U, N> lanes{};
        for (sizetype i = 0; i < N; ++i)
            lanes[i] = ((bits >> i) & 1ull) ? U(~U(0)) : U(0);
        return cpu_pack<CleanM>(lanes);
    }
}

template <intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline auto cpu_default_cmp_mask(u64 bits, sizetype n) noexcept {
    if constexpr (arithmetic_type<V>) {
        return (bits & 1ull) != 0;
    }
    else {
        return static_cast<mmask_for_elements_t<64>>(bits & ((n >= 64) ? ~u64(0) : ((u64(1) << n) - 1)));
    }
}

__RAZE_VX_NAMESPACE_END
#endif
