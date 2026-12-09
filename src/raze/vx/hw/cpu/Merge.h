#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MERGE_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>

__RAZE_VX_NAMESPACE_BEGIN

template <intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V select_zero_(cpu_tag) noexcept {
    return V{};
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V select_(cpu_tag, V x, V y, M mask) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ax = cpu_unpack<T>(x);
    auto ay = cpu_unpack<T>(y);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            ay[i] = ax[i];

    return cpu_pack<V>(ay);
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline V select_(cpu_tag, V x, M mask) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto ax = cpu_unpack<T>(x);

    std::array<T, N> r{};

    for (sizetype i = 0; i < N; ++i)
        r[i] = ((bits >> i) & 1ull) ? ax[i] : T(0);

    return cpu_pack<V>(r);
}

__RAZE_VX_NAMESPACE_END
#endif
