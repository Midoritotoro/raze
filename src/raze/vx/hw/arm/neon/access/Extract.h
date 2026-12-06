#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_EXTRACT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_EXTRACT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V>
raze_nodiscard raze_always_inline T extract_(armneon_tag, V v, u8 i) noexcept {
    if constexpr (sizeof(T) == 1) {
        const u8 raw = vgetq_lane_u8(vqtbl1q_u8(neon_u8(v), vdupq_n_u8(i & 15u)), 0);
        return math::bit_cast<T>(raw);
    }
    else if constexpr (sizeof(T) == 2) {
        const u16 base = static_cast<u16>((i & 7u) * 2u);
        const uint8x16_t idx = vreinterpretq_u8_u16(vdupq_n_u16(static_cast<u16>((base + 1u) << 8 | base)));
        const u16 raw = vgetq_lane_u16(vreinterpretq_u16_u8(vqtbl1q_u8(neon_u8(v), idx)), 0);
        return math::bit_cast<T>(raw);
    }
    else if constexpr (sizeof(T) == 4) {
        const auto u = neon_u32(v);
        u32 raw{};
        switch (i & 3u) {
            case 0: raw = vgetq_lane_u32(u, 0); break;
            case 1: raw = vgetq_lane_u32(u, 1); break;
            case 2: raw = vgetq_lane_u32(u, 2); break;
            default: raw = vgetq_lane_u32(u, 3); break;
        }
        return math::bit_cast<T>(raw);
    }
    else {
        const auto u = neon_u64(v);
        const u64 raw = ((i & 1u) == 0) ? vgetq_lane_u64(u, 0) : vgetq_lane_u64(u, 1);
        return math::bit_cast<T>(raw);
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline T extract_(armneon_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    if constexpr (std::is_same_v<T, f32>)      return vgetq_lane_f32(neon_f32(v), static_cast<int>(I));
    else if constexpr (std::is_same_v<T, f64>) return vgetq_lane_f64(neon_f64(v), static_cast<int>(I));
    else if constexpr (sizeof(T) == 1)         return math::bit_cast<T>(vgetq_lane_u8(neon_u8(v), static_cast<int>(I)));
    else if constexpr (sizeof(T) == 2)         return math::bit_cast<T>(vgetq_lane_u16(neon_u16(v), static_cast<int>(I)));
    else if constexpr (sizeof(T) == 4)         return math::bit_cast<T>(vgetq_lane_u32(neon_u32(v), static_cast<int>(I)));
    else                                       return math::bit_cast<T>(vgetq_lane_u64(neon_u64(v), static_cast<int>(I)));
}

template <neon_intrin_type Extract, arch::ISA ISA, neon_intrin_type V, sizetype I>
raze_nodiscard raze_always_inline Extract extract_vector_(armneon_tag, V v, std::integral_constant<sizetype, I>) noexcept {
    static_assert(sizeof(V) == sizeof(Extract) && I == 0);
    return as<Extract>(v);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_EXTRACT_H_
