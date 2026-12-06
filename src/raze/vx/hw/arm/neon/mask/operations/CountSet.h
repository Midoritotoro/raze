#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_COUNTSET_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_COUNTSET_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/MaskAnd.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline sizetype count_set_(armneon_tag, M x) noexcept {
    constexpr sizetype total = sizeof(M) / sizeof(T);
    if constexpr (N == 0)
        return 0;
    else if constexpr (N == 1) {
        if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(vgetq_lane_u8(neon_u8(x), 0) & 1u);
        else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(vgetq_lane_u16(neon_u16(x), 0) & 1u);
        else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(vgetq_lane_u32(neon_u32(x), 0) & 1u);
        else                               return static_cast<sizetype>(vgetq_lane_u64(neon_u64(x), 0) & 1u);
    }
    else if constexpr (N < total) {
        if constexpr (N * sizeof(T) == 8) {
            if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s8(vget_low_s8(neon_s8(x)))));
            else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s16(vget_low_s16(neon_s16(x)))));
            else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddv_s32(vget_low_s32(neon_s32(x)))));
        }
        else {
            const auto masked = vextq_u8(vdupq_n_u8(0), neon_u8(x), N * sizeof(T));
            if constexpr (sizeof(T) == 1)      return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s8(vreinterpretq_s8_u8(masked))));
            else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s16(vreinterpretq_s16_u8(masked))));
            else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s32(vreinterpretq_s32_u8(masked))));
        }
    }
    else if constexpr (sizeof(T) == 1) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s8(neon_s8(x))));
    else if constexpr (sizeof(T) == 2) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s16(neon_s16(x))));
    else if constexpr (sizeof(T) == 4) return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s32(neon_s32(x))));
    else                               return static_cast<sizetype>(-static_cast<std::ptrdiff_t>(vaddvq_s64(neon_s64(x))));
}

template <arch::ISA ISA, sizetype N, arithmetic_type T, neon_mask_type M, neon_mask_type ControlMask>
raze_nodiscard raze_always_inline sizetype count_set_(armneon_tag, M x, ControlMask mask) noexcept {
    return count_set_<ISA, N, T>(armneon_tag{}, mask_and_<ISA, T>(armneon_tag{}, x, as<M>(mask)));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_COUNTSET_H_
