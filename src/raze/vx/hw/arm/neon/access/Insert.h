#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_INSERT_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_INSERT_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Access.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, neon_intrin_type V, arithmetic_type T>
raze_always_inline void insert_(armneon_tag, V& v, u8 i, T x) noexcept {
    if constexpr (sizeof(T) == 1) {
        const auto m = vceqq_u8(neon_iota_u8(), vdupq_n_u8(i));
        v = as<V>(vbslq_u8(m, vdupq_n_u8(static_cast<u8>(x)), neon_u8(v)));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto val = math::bit_cast<u16>(x);
        const auto m = vceqq_u16(neon_iota_u16(), vdupq_n_u16(static_cast<u16>(i)));
        v = as<V>(vbslq_u16(m, vdupq_n_u16(val), neon_u16(v)));
    }
    else if constexpr (sizeof(T) == 4) {
        const auto val = math::bit_cast<u32>(x);
        auto u = neon_u32(v);
        switch (i & 3u) {
            case 0: u = vsetq_lane_u32(val, u, 0); break;
            case 1: u = vsetq_lane_u32(val, u, 1); break;
            case 2: u = vsetq_lane_u32(val, u, 2); break;
            default: u = vsetq_lane_u32(val, u, 3); break;
        }
        v = as<V>(u);
    }
    else {
        const auto val = math::bit_cast<u64>(x);
        auto u = neon_u64(v);
        u = ((i & 1u) == 0) ? vsetq_lane_u64(val, u, 0) : vsetq_lane_u64(val, u, 1);
        v = as<V>(u);
    }
}

template <arch::ISA ISA, neon_intrin_type V, sizetype I, neon_intrin_type Insert>
raze_always_inline void insert_vector_(armneon_tag, V& v, std::integral_constant<sizetype, I>, Insert ins) noexcept {
    static_assert(sizeof(V) == sizeof(Insert) && I == 0);
    v = as<V>(ins);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_ACCESS_INSERT_H_
