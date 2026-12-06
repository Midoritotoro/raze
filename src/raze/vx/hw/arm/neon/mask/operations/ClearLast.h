#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_CLEARLAST_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_CLEARLAST_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/cpu/Mask.h>
#include <src/raze/vx/hw/SimdMaskTypeCheck.h>
#include <src/raze/vx/hw/arm/neon/mask/operations/ToBitmask.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, sizetype N, bool Unsafe, neon_mask_type M>
raze_nodiscard raze_always_inline M clear_last_(armneon_tag, M x) noexcept {
    const auto bits = neon_to_bitmask_impl<T>(x);
    if constexpr (!Unsafe) {
        if (bits == 0)
            return x;
    }
    const u32 lead = static_cast<u32>(math::clz_n_bits<ISA, N, Unsafe>(bits));
    const u32 pos = (static_cast<u32>(N) - 1u) - lead;
    return neon_clear_lane<T>(x, pos);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_MASK_OPERATIONS_CLEARLAST_H_
