#ifndef RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_
#define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_
#include <src/raze/vx/hw/ArchTag.h>
#if defined(raze_processor_x86)
#include <src/raze/vx/hw/x86/shuffle/SlideRightMerge.h>

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif // defined(raze_cpp_msvc)

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
raze_always_inline V slide_left_merge_(x86_tag, const V& x, const V& y, std::integral_constant<sizetype, Slide>) noexcept {
    if constexpr (Slide == 0) return x;
    else if constexpr (Slide >= V::size()) return y;
    else return slide_right_merge_(x86_tag{}, y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
raze_always_inline V slide_left_merge_(x86_tag, const V& x, const V& y, i32 sh) noexcept {
    if (sh <= 0) return x;
    if (sh >= static_cast<i32>(V::size())) return y;
    return slide_right_merge_(x86_tag{}, y, x, static_cast<i32>(V::size()) - sh);
}

__RAZE_VX_NAMESPACE_END

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(on)
#endif // defined(raze_cpp_msvc)
#endif // defined(raze_processor_x86)
#endif
