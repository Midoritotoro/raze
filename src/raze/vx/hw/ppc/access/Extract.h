#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ACCESS_EXTRACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_PPC_ACCESS_EXTRACT_H_
#include <src/raze/vx/hw/ppc/PpcCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V>
raze_nodiscard raze_always_inline T extract_(ppc_tag, V v, u8 i) noexcept {
    if constexpr (sizeof(T) == 1) {
        const u8 raw = vec_extract(ppc_u8(v), i & 15u);
        return math::bit_cast<T>(raw);
    }
    else if constexpr (sizeof(T) == 2) {
        const u16 raw = vec_extract(ppc_u16(v), i & 7u);
        return math::bit_cast<T>(raw);
    }
    else if constexpr (sizeof(T) == 4) {
        const u32 raw = vec_extract(ppc_u32(v), i & 3u);
        return math::bit_cast<T>(raw);
    }
    else {
#if RAZE_HAS_VSX_SUPPORT
        const u64 raw = static_cast<u64>(vec_extract(ppc_u64(v), i & 1u));
        return math::bit_cast<T>(raw);
#else
        return cpu_extract<T>(v, i);
#endif
    }
}

template <arch::ISA ISA, arithmetic_type T, ppc_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(ppc_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return vec_extract(ppc_f32(v), static_cast<int>(I));
#if RAZE_HAS_VSX_SUPPORT
    else if constexpr (std::is_same_v<T, f64>) return vec_extract(ppc_f64(v), static_cast<int>(I));
    else if constexpr (sizeof(T) == 8)         return math::bit_cast<T>(static_cast<u64>(vec_extract(ppc_u64(v), static_cast<int>(I))));
#endif
    else if constexpr (sizeof(T) == 1)         return math::bit_cast<T>(vec_extract(ppc_u8(v), static_cast<int>(I)));
    else if constexpr (sizeof(T) == 2)         return math::bit_cast<T>(vec_extract(ppc_u16(v), static_cast<int>(I)));
    else                                       return math::bit_cast<T>(vec_extract(ppc_u32(v), static_cast<int>(I)));
}

template <ppc_intrin_type Extract, arch::ISA ISA, ppc_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(ppc_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    static_assert(sizeof(V) == sizeof(Extract) && I == 0);
    return as<Extract>(v);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_power) && RAZE_HAS_VMX_SUPPORT
#endif

