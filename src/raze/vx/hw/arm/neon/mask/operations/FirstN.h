#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FIRSTN_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FIRSTN_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, u32 N, neon_mask_type M, arithmetic_type T>
raze_nodiscard raze_always_inline M first_n_(armneon_tag, u32 elements) noexcept {
    const u32 c = (elements > N) ? N : elements;
    if constexpr (sizeof(T) == 1)      return as<M>(vcltq_u8(neon_iota_u8(), vdupq_n_u8(static_cast<u8>(c))));
    else if constexpr (sizeof(T) == 2) return as<M>(vcltq_u16(neon_iota_u16(), vdupq_n_u16(static_cast<u16>(c))));
    else if constexpr (sizeof(T) == 4) return as<M>(vcltq_u32(neon_iota_u32(), vdupq_n_u32(c)));
    else                               return as<M>(vcltq_u64(neon_iota_u64(), vdupq_n_u64(static_cast<u64>(c))));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_FIRSTN_H_
