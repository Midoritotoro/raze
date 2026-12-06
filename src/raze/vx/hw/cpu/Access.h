#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_CPU_ACCESS_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_CPU_ACCESS_H_
#include <src/raze/vx/hw/cpu/CpuCommon.h>
#include <cstring>

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, intrin_or_arithmetic_type V, arithmetic_type T>
raze_always_inline void insert_(cpu_tag, V& v, u8 i, T x) noexcept {
    if constexpr (arithmetic_type<V>) {
        v = static_cast<V>(x);
    }
    else {
        auto arr = cpu_unpack<T>(v);
        arr[i] = x;
        v = cpu_pack<V>(arr);
    }
}

template <arch::ISA ISA, intrin_type V, sizetype I, intrin_type Insert>
raze_always_inline void insert_vector_(cpu_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    if constexpr (sizeof(V) == sizeof(Insert)) {
        v = as<V>(ins);
    }
    else {
        std::array<u8, sizeof(V)> dst{};
        std::memcpy(dst.data(), &v, sizeof(V));
        std::memcpy(dst.data() + I * sizeof(Insert), &ins, sizeof(Insert));
        std::memcpy(&v, dst.data(), sizeof(V));
    }
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V>
raze_nodiscard raze_always_inline T extract_(cpu_tag, V v, u8 i) noexcept {
    if constexpr (arithmetic_type<V>)
        return static_cast<T>(v);
    else
        return cpu_unpack<T>(v)[i];
}

template <arch::ISA ISA, arithmetic_type T, intrin_or_arithmetic_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(cpu_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    return extract_<ISA, T>(cpu_tag{}, v, static_cast<u8>(I));
}

template <intrin_type Extract, arch::ISA ISA, intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(cpu_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (sizeof(V) == sizeof(Extract)) {
        return as<Extract>(v);
    }
    else {
        std::array<u8, sizeof(V)> src{};
        std::memcpy(src.data(), &v, sizeof(V));
        Extract out{};
        std::memcpy(&out, src.data() + I * sizeof(Extract), sizeof(Extract));
        return out;
    }
}

__RAZE_VX_NAMESPACE_END
#endif
