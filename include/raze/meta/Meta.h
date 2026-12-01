#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_META_META_H_)
#    define RAZE_P10_INCLUDE_RAZE_META_META_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_META_META_H_)
#    define RAZE_P20_INCLUDE_RAZE_META_META_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_META_META_H_)
#    define RAZE_P30_INCLUDE_RAZE_META_META_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_META_META_H_)
#    define RAZE_P40_INCLUDE_RAZE_META_META_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_META_META_H_)
#    define RAZE_P50_INCLUDE_RAZE_META_META_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_META_META_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_META_META_H_ 1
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

#include <src/raze/meta/tuple/algorithm/AllOf.h>
#include <src/raze/meta/tuple/algorithm/AnyOf.h>
#include <src/raze/meta/tuple/algorithm/NoneOf.h>
#include <src/raze/meta/tuple/algorithm/Count.h>
#include <src/raze/meta/tuple/algorithm/FindIndexIf.h>
#include <src/raze/meta/tuple/algorithm/FindLastIndexIf.h>

#include <src/raze/meta/tuple/algorithm/ForEach.h>
#include <src/raze/meta/tuple/algorithm/VisitAt.h>
#include <src/raze/meta/tuple/algorithm/Transform.h>
#include <src/raze/meta/tuple/algorithm/Generate.h>

#include <src/raze/meta/tuple/algorithm/Fold.h>
#include <src/raze/meta/tuple/algorithm/Reduce.h>
#include <src/raze/meta/tuple/algorithm/Scan.h>

#include <src/raze/meta/tuple/algorithm/Slice.h>
#include <src/raze/meta/tuple/algorithm/Cat.h>
#include <src/raze/meta/tuple/algorithm/Chunk.h>
#include <src/raze/meta/tuple/algorithm/Interleave.h>
#include <src/raze/meta/tuple/algorithm/Modify.h>
#include <src/raze/meta/tuple/algorithm/Filter.h>
#include <src/raze/meta/tuple/algorithm/Flatten.h>
#include <src/raze/meta/tuple/algorithm/Reorder.h>
#include <src/raze/meta/tuple/algorithm/Zip.h>
#else
#  undef __RAZE_HDR_ENTER__
#endif
