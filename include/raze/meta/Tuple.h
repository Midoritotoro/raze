#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_META_TUPLE_H_)
#    define RAZE_P10_INCLUDE_RAZE_META_TUPLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_META_TUPLE_H_)
#    define RAZE_P20_INCLUDE_RAZE_META_TUPLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_META_TUPLE_H_)
#    define RAZE_P30_INCLUDE_RAZE_META_TUPLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_META_TUPLE_H_)
#    define RAZE_P40_INCLUDE_RAZE_META_TUPLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_META_TUPLE_H_)
#    define RAZE_P50_INCLUDE_RAZE_META_TUPLE_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_META_TUPLE_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_META_TUPLE_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/meta/tuple/storage/Tuple.h>
#include <src/raze/meta/tuple/storage/Traits.h>
#include <src/raze/meta/tuple/storage/View.h>
#include <src/raze/meta/tuple/storage/Apply.h>
#else
#  undef __RAZE_HDR_ENTER__
#endif
