#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#    define RAZE_P10_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#    define RAZE_P20_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#    define RAZE_P30_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#    define RAZE_P40_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#    define RAZE_P50_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_)
#  define RAZE_GUARD_SRC_RAZE_VX_HW_X86_REDUCE_REDUCEADDTYPE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/vx/hw/x86/cast/As.h>


__RAZE_VX_NAMESPACE_BEGIN

template <class T>
using reduce_type = std::conditional_t<std::is_floating_point_v<T>, f64,
    std::conditional_t<std::is_unsigned_v<T>, u64, i64>>;

__RAZE_VX_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
