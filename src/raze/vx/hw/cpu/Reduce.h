#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_REDUCE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_REDUCE_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/cpu/Arithmetic.h>
#include <src/raze/vx/hw/cpu/Construct.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <src/raze/vx/hw/x86/reduce/ReduceAddType.h>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(cpu_tag, V x, Reduce reduce) noexcept {
    if constexpr (arithmetic_type<V>) {
        return static_cast<T>(x);
    }
    else {
        constexpr sizetype N = cpu_lanes_v<T, V>;
        const auto arr = cpu_unpack<T>(x);
        T acc = arr[0];

        for (sizetype i = 1; i < N; ++i) {
            const V a = broadcast_<ISA, V>(cpu_tag{}, acc);
            const V b = broadcast_<ISA, V>(cpu_tag{}, arr[i]);
            acc = extract_<ISA, T>(cpu_tag{}, reduce(a, b), static_cast<u8>(0));
        }

        return acc;
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(cpu_tag, V x) noexcept {
    using ReduceType = reduce_type<T>;
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const auto arr = cpu_unpack<T>(x);

    ReduceType sum = 0;
    for (sizetype i = 0; i < N; ++i)
        sum += static_cast<ReduceType>(arr[i]);

    return sum;
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(cpu_tag, V x, M mask) noexcept {
    using ReduceType = reduce_type<T>;
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto arr = cpu_unpack<T>(x);
    ReduceType sum = 0;

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            sum += static_cast<ReduceType>(arr[i]);

    return sum;
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline reduce_type<T> reduce_add_(cpu_tag, V x, M mask, V src) noexcept {
    using ReduceType = reduce_type<T>;
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto arr = cpu_unpack<T>(x);
    const auto asrc = cpu_unpack<T>(src);

    ReduceType sum = 0;

    for (sizetype i = 0; i < N; ++i)
        sum += static_cast<ReduceType>(((bits >> i) & 1ull) ? arr[i] : asrc[i]);

    return sum;
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline T horizontal_min_(cpu_tag, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const auto arr = cpu_unpack<T>(x);
    T r = arr[0];

    for (sizetype i = 1; i < N; ++i)
        r = cpu_scalar_ops<T>::vmin(r, arr[i]);

    return r;
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(cpu_tag, V x, M mask) noexcept {
    return horizontal_min_<ISA, T>(cpu_tag{}, select_<ISA, T>(cpu_tag{}, x, mask));
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline T horizontal_min_(cpu_tag, V x, M mask, V src) noexcept {
    return horizontal_min_<ISA, T>(cpu_tag{}, select_<ISA, T>(cpu_tag{}, x, src, mask));
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline T horizontal_max_(cpu_tag, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const auto arr = cpu_unpack<T>(x);

    T r = arr[0];

    for (sizetype i = 1; i < N; ++i)
        r = cpu_scalar_ops<T>::vmax(r, arr[i]);

    return r;
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(cpu_tag, V x, M mask) noexcept {
    return horizontal_max_<ISA, T>(cpu_tag{}, select_<ISA, T>(cpu_tag{}, x, mask));
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, raw_mask_type M>
raze_nodiscard raze_always_inline T horizontal_max_(cpu_tag, V x, M mask, V src) noexcept {
    return horizontal_max_<ISA, T>(cpu_tag{}, select_<ISA, T>(cpu_tag{}, x, src, mask));
}

__RAZE_VX_NAMESPACE_END
#endif
