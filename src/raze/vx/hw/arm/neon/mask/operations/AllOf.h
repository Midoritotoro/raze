#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ALLOF_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ALLOF_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline bool all_of_(armneon_tag, M x) noexcept {
    constexpr sizetype total = sizeof(M) / sizeof(T);
    if constexpr (N == 0)
        return true;
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return vgetq_lane_u8(neon_u8(x), 0) != 0;
        else if constexpr (sizeof(T) == 2) return vgetq_lane_u16(neon_u16(x), 0) != 0;
        else if constexpr (sizeof(T) == 4) return vgetq_lane_u32(neon_u32(x), 0) != 0;
        else                               return vgetq_lane_u64(neon_u64(x), 0) != 0;
    }
    else if constexpr (N < total) {
        if constexpr (N * sizeof(T) == 8) {
            if constexpr (sizeof(T) == 1)      return vminv_u8(vget_low_u8(neon_u8(x))) != 0;
            else if constexpr (sizeof(T) == 2) return vminv_u16(vget_low_u16(neon_u16(x))) != 0;
            else                               return vminv_u32(vget_low_u32(neon_u32(x))) != 0;
        }
        else {
            const auto padded = vextq_u8(vdupq_n_u8(0xFFu), neon_u8(x), N * sizeof(T));
            if constexpr (sizeof(T) == 1)      return vminvq_u8(padded) != 0;
            else if constexpr (sizeof(T) == 2) return vminvq_u16(vreinterpretq_u16_u8(padded)) != 0;
            else                               return vminvq_u32(vreinterpretq_u32_u8(padded)) != 0;
        }
    }
    else if constexpr (sizeof(T) == 1) return vminvq_u8(neon_u8(x)) != 0;
    else if constexpr (sizeof(T) == 2) return vminvq_u16(neon_u16(x)) != 0;
    else                               return vminvq_u32(neon_u32(x)) != 0;
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline bool all_of_(armneon_tag, M x, ControlMask mask) noexcept {
    return all_of_<ISA, N, T>(armneon_tag{}, as<M>(vornq_u8(neon_u8(x), neon_u8(mask))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_ALLOF_H_
