#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDELEFTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_ARM_SVE_SHUFFLE_SLIDELEFTMERGE_H_
#include <src/raze/vx/hw/arm/sve/SveCommon.h>
#include <src/raze/vx/hw/arm/neon/shuffle/SlideLeftMerge.h>
#include <src/raze/vx/hw/common/PatternsCheck.h>
#include <src/raze/vx/hw/cpu/Shuffle.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SveShuffleCommon.h>
#include <src/raze/vx/hw/arm/sve/shuffle/SlideRightMerge.h>

#if defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept
    requires (sve_native_simd<V>)
{
    return slide_right_merge_(armsve_tag{}, y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, const V& x, const V& y, i32 sh) noexcept 
    requires (sve_native_simd<V>)
{
    return slide_right_merge_(armsve_tag{}, y, x, static_cast<i32>(V::size()) - sh);
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V>
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, V x, V y, i32 sh) noexcept {
    const std::size_t vl = static_cast<std::size_t>(sve_vl_for<V, T>());
    if (sh <= 0) return x;
    if (static_cast<std::size_t>(sh) >= vl) return y;
    return slide_right_merge_<ISA, T>(armsve_tag{}, y, x, static_cast<i32>(vl - static_cast<std::size_t>(sh)));
}

template <arch::ISA ISA, arithmetic_type T, sve_sizeless_type V, sizetype Slide>
raze_nodiscard raze_always_inline V slide_left_merge_(armsve_tag, V x, V y, std::integral_constant<sizetype, Slide>) noexcept {
    return slide_left_merge_<ISA, T>(armsve_tag{}, x, y, static_cast<i32>(Slide));
}

__RAZE_VX_NAMESPACE_END

#endif // defined(raze_processor_arm_64) && __RAZE_CUR_HAS_SVE
#endif
