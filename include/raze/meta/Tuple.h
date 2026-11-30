#if !defined(RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_)
#  define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_INCLUDE_RAZE_META_TUPLE_H_ 50
#    endif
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
