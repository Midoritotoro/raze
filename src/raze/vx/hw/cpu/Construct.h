#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CONSTRUCT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_CONSTRUCT_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V zero_(cpu_tag) noexcept {
    V v{};
    std::memset(&v, 0, sizeof(V));
    return v;
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V zero_(cpu_tag, M) noexcept {
    return zero_<ISA, V, T>(cpu_tag{});
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V zero_(cpu_tag, M mask, V src) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    auto arr = cpu_unpack<T>(src);
    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            arr[i] = T(0);
    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V all_bits_(cpu_tag) noexcept {
    if constexpr (arithmetic_type<V>) {
        using U = typename IntegerForSizeof<V>::Unsigned;
        return math::bit_cast<V>(static_cast<U>(~U(0)));
    }
    else {
        V v{};
        std::memset(&v, 0xFF, sizeof(V));
        return v;
    }
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(cpu_tag, M mask) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ones = cpu_unpack<T>(all_bits_<ISA, V, T>(cpu_tag{}));
    std::array<T, N> arr{};
    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            arr[i] = ones[i];
    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V all_bits_(cpu_tag, M mask, V src) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ones = cpu_unpack<T>(all_bits_<ISA, V, T>(cpu_tag{}));
    auto arr = cpu_unpack<T>(src);
    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            arr[i] = ones[i];
    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_nodiscard raze_always_inline V broadcast_(cpu_tag, T value) noexcept {
    if constexpr (arithmetic_type<V>) {
        return static_cast<V>(value);
    }
    else {
        constexpr sizetype N = cpu_lanes_v<T, V>;
        std::array<T, N> arr{};
        for (sizetype i = 0; i < N; ++i)
            arr[i] = value;
        return cpu_pack<V>(arr);
    }
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(cpu_tag, T value, M mask) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    std::array<T, N> arr{};
    for (sizetype i = 0; i < N; ++i)
        arr[i] = ((bits >> i) & 1ull) ? value : T(0);
    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, raw_mask_type M>
raze_nodiscard raze_always_inline V broadcast_(cpu_tag, T value, M mask, V src) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);
    auto arr = cpu_unpack<T>(src);
    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            arr[i] = value;
    return cpu_pack<V>(arr);
}

__RAZE_VX_NAMESPACE_END
#endif
