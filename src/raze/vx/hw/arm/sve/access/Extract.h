#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ACCESS_EXTRACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ACCESS_EXTRACT_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/access/Extract.h>
#include <src/raze/vx/hw/cpu/Access.h>
#include <cstring>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V>
raze_nodiscard raze_always_inline T extract_(armsve_tag, V v, u8 i) noexcept {
    const svbool_t pg = sve_whilelt<T>(0u, static_cast<u32>(i));
    if constexpr (std::is_same_v<T, f32>)      return svlasta_f32(pg, sve_f32(v));
    else if constexpr (std::is_same_v<T, f64>) return svlasta_f64(pg, sve_f64(v));
    else if constexpr (sizeof(T) == 1)         return math::bit_cast<T>(svlasta_u8(pg, sve_u8(v)));
    else if constexpr (sizeof(T) == 2)         return math::bit_cast<T>(svlasta_u16(pg, sve_u16(v)));
    else if constexpr (sizeof(T) == 4)         return math::bit_cast<T>(svlasta_u32(pg, sve_u32(v)));
    else                                       return math::bit_cast<T>(svlasta_u64(pg, sve_u64(v)));
}

template <arch::ISA ISA, arithmetic_type T, sve_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(armsve_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    return extract_<ISA, T>(armsve_tag{}, v, static_cast<u8>(I));
}

template <intrin_type Extract, arch::ISA ISA, sve_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(armsve_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (sizeof(V) == sizeof(Extract)) {
        return as<Extract>(v);
    }
    else {
        alignas(64) u8 buf[sizeof(V)];
        svst1_u8(svptrue_b8(), buf, sve_u8(v));
        Extract out{};
        std::memcpy(&out, buf + I * sizeof(Extract), sizeof(Extract));
        return out;
    }
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_ACCESS_EXTRACT_H_
