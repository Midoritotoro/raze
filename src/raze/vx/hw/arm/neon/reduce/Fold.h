#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_FOLD_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_FOLD_H_
#include <src/raze/vx/hw/arm/neon/NeonCommon.h>
#include <src/raze/vx/hw/arm/neon/access/Extract.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <arch::ISA ISA, arithmetic_type T, neon_intrin_type V, class Reduce>
raze_nodiscard raze_always_inline T mirror_fold_(armneon_tag, V x, Reduce reduce) noexcept {
    if constexpr (sizeof(T) <= 8)
        x = reduce(x, as<V>(vextq_u8(neon_u8(x), neon_u8(x), 8)));
    if constexpr (sizeof(T) <= 4)
        x = reduce(x, as<V>(vextq_u8(neon_u8(x), neon_u8(x), 4)));
    if constexpr (sizeof(T) <= 2)
        x = reduce(x, as<V>(vextq_u8(neon_u8(x), neon_u8(x), 2)));
    if constexpr (sizeof(T) == 1)
        x = reduce(x, as<V>(vextq_u8(neon_u8(x), neon_u8(x), 1)));
    return extract_<ISA, T>(armneon_tag{}, x, std::integral_constant<sizetype, 0>{});
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_NEON_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_NEON_REDUCE_FOLD_H_
