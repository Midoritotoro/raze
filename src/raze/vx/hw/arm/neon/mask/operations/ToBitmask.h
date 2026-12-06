#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOBITMASK_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOBITMASK_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline auto neon_to_bitmask_impl(M m) noexcept {
    constexpr sizetype N = 16 / sizeof(T);
    using MaskType = mmask_for_elements_t<N>;

    if constexpr (sizeof(T) == 1) {
        const auto weights = vreinterpretq_u8_u64(vdupq_n_u64(0x8040201008040201ull));
        const auto t0 = vandq_u8(neon_u8(m), weights);
        const auto t1 = vpaddq_u8(t0, t0);
        const auto t2 = vpaddq_u8(t1, t1);
        const auto t3 = vpaddq_u8(t2, t2);
        return static_cast<MaskType>(vgetq_lane_u16(vreinterpretq_u16_u8(t3), 0));
    }
    else if constexpr (sizeof(T) == 2) {
        const auto weights = vreinterpretq_u16_u64(vdupq_n_u64(0x0008000400020001ull));
        const auto t0 = vandq_u16(neon_u16(m), weights);
        const auto t1 = vpaddq_u16(t0, t0);
        const auto t2 = vpaddq_u16(t1, t1);
        const u32 r = vgetq_lane_u32(vreinterpretq_u32_u16(t2), 0);
        return static_cast<MaskType>((r | (r >> 12)) & 0xFFu);
    }
    else if constexpr (sizeof(T) == 4) {
        const auto weights = vreinterpretq_u32_u64(vdupq_n_u64(0x0000000200000001ull));
        const auto t0 = vandq_u32(neon_u32(m), weights);
        const auto t1 = vpaddq_u32(t0, t0);
        const u64 r = vgetq_lane_u64(vreinterpretq_u64_u32(t1), 0);
        return static_cast<MaskType>((r | (r >> 30)) & 0xFu);
    }
    else {
        const u64 packed = vget_lane_u64(vreinterpret_u64_u32(vmovn_u64(neon_u64(m))), 0);
        return static_cast<MaskType>((packed >> 31) & 3u);
    }
}

template <arch::ISA ISA, arithmetic_type T, neon_mask_type M>
raze_nodiscard raze_always_inline auto to_bitmask_(armneon_tag, M x) noexcept {
    return neon_to_bitmask_impl<T>(x);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_TOBITMASK_H_
