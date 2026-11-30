#if !defined(RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_)
#  define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_VX_HW_X86_MEMORY_ALIGNMENTPOLICY_H_ 50
#    endif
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
