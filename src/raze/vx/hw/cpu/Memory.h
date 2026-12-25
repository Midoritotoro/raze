#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MEMORY_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_MEMORY_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <src/raze/vx/hw/x86/memory/AlignmentPolicy.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V loada_(cpu_tag, const void* mem) noexcept {
    V v{};
    std::memcpy(&v, mem, sizeof(V));
    return v;
}

template <arch::ISA ISA, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline V loadu_(cpu_tag, const void* mem) noexcept {
    V v{};
    std::memcpy(&v, mem, sizeof(V));
    return v;
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(cpu_tag, const void* mem, Policy = Policy{}) noexcept {
    return loadu_<ISA, V>(cpu_tag{}, mem);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, bool Safe, raw_mask_type M>
raze_nodiscard raze_always_inline V maskz_loadu_(cpu_tag, const void* mem, M mask) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;

    const u64 bits = cpu_unpack_mask<T, N>(mask);
    const auto* ptr = static_cast<const unsigned char*>(mem);

    std::array<T, N> arr{};

    for (sizetype i = 0; i < N; ++i) {
        if ((bits >> i) & 1ull)
            std::memcpy(&arr[i], ptr + i * sizeof(T), sizeof(T));
    }

    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, bool Safe, raw_mask_type M>
raze_nodiscard raze_always_inline V maskz_loada_(cpu_tag, const void* mem, M mask) noexcept {
    return maskz_loadu_<ISA, V, T, Safe>(cpu_tag{}, mem, mask);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, bool Safe, raw_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(cpu_tag, const void* mem, M mask, Policy = Policy{}) noexcept {
    return maskz_loadu_<ISA, V, T, Safe>(cpu_tag{}, mem, mask);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, bool Safe, raw_mask_type M>
raze_nodiscard raze_always_inline V mask_loadu_(cpu_tag, const void* mem, M mask, V src) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    const auto* ptr = static_cast<const unsigned char*>(mem);
    auto arr = cpu_unpack<T>(src);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            std::memcpy(&arr[i], ptr + i * sizeof(T), sizeof(T));

    return cpu_pack<V>(arr);
}

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T, bool Safe, raw_mask_type M>
raze_nodiscard raze_always_inline V mask_loada_(cpu_tag, const void* mem, M mask, V src) noexcept {
    return mask_loadu_<ISA, V, T, Safe>(cpu_tag{}, mem, mask, src);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, intrin_or_arithmetic_type V, raw_mask_type M, class Policy = unaligned_policy>
raze_nodiscard raze_always_inline V load_(cpu_tag, const void* mem, M mask, V src, Policy = Policy{}) noexcept {
    return mask_loadu_<ISA, V, T, Safe>(cpu_tag{}, mem, mask, src);
}

template <intrin_or_arithmetic_type V>
raze_always_inline void storea_(cpu_tag, void* mem, V x) noexcept {
    std::memcpy(mem, &x, sizeof(V));
}

template <intrin_or_arithmetic_type V>
raze_always_inline void storeu_(cpu_tag, void* mem, V x) noexcept {
    std::memcpy(mem, &x, sizeof(V));
}

template <intrin_or_arithmetic_type V, class Policy = unaligned_policy>
raze_always_inline void store_(cpu_tag, void* mem, V x, Policy = Policy{}) noexcept {
    std::memcpy(mem, &x, sizeof(V));
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void mask_storeu_(cpu_tag, void* mem, M mask, V x) noexcept {
    constexpr sizetype N = cpu_lanes_v<T, V>;
    const u64 bits = cpu_unpack_mask<T, N>(mask);

    auto* ptr = static_cast<unsigned char*>(mem);
    const auto arr = cpu_unpack<T>(x);

    for (sizetype i = 0; i < N; ++i)
        if ((bits >> i) & 1ull)
            std::memcpy(ptr + i * sizeof(T), &arr[i], sizeof(T));
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, intrin_or_arithmetic_type V, raw_mask_type M>
raze_always_inline void mask_storea_(cpu_tag, void* mem, M mask, V x) noexcept {
    mask_storeu_<ISA, T, Safe>(cpu_tag{}, mem, mask, x);
}

template <arch::ISA ISA, arithmetic_type T, bool Safe, intrin_or_arithmetic_type V, raw_mask_type M, class Policy = unaligned_policy>
raze_always_inline void store_(cpu_tag, void* mem, M mask, V x, Policy = Policy{}) noexcept {
    mask_storeu_<ISA, T, Safe>(cpu_tag{}, mem, mask, x);
}

template <i32 Strategy>
raze_always_inline void prefetch_(cpu_tag, const void* address) noexcept {
#if defined(raze_cpp_clang) || defined(raze_cpp_gnu)
    __builtin_prefetch(address);
#else
    (void)address;
#endif
}

__RAZE_VX_NAMESPACE_END
#endif
