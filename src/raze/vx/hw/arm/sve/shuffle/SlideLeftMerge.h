#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDELEFTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDELEFTMERGE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideLeftMerge.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SlideRightMerge.h>

#if defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
    requires (sve_native_simd<V>)
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    return slide_right_merge_(armsve_tag{}, y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
    requires (sve_native_simd<V>)
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, const V& x, const V& y, i32 sh) noexcept {
    return slide_right_merge_(armsve_tag{}, y, x, static_cast<i32>(V::size()) - sh);
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && RAZE_HAS_SVE_SUPPORT
#endif // RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDELEFTMERGE_H_
