#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_SHUFFLE_SLIDELEFTMERGE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/shuffle/SlideRightMerge.h>

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(off)
#endif // defined(raze_cpp_msvc)

__RAZE_VX_NAMESPACE_BEGIN

template <simd_type V, sizetype Slide>
raze_always_inline V slide_left_merge_(const V& x, const V& y, std::integral_constant<sizetype, Slide> slide) noexcept {
    return slide_right_merge_(y, x, std::integral_constant<sizetype, V::size() - Slide>{});
}

template <simd_type V>
raze_always_inline V slide_left_merge_(const V& x, const V& y, i32 sh) noexcept {
    return slide_right_merge_(y, x, V::size() - sh);
}

__RAZE_VX_NAMESPACE_END

#if defined(raze_cpp_msvc)
#pragma strict_gs_check(on)
#endif // defined(raze_cpp_msvc)
#else
#  undef __RAZE_HDR_ENTER__
#endif
