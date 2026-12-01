#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/RazeNamespace.h>
#include <type_traits>


__RAZE_VX_NAMESPACE_BEGIN

struct aligned_policy {
    static constexpr bool alignment = true;
};

struct unaligned_policy {
    static constexpr bool alignment = false;
};

template <class Policy>
constexpr inline auto is_aligned_v = std::remove_cvref_t<Policy>::alignment;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
