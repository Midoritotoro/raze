#if defined(__RAZE_IN_FOREACH_PASS)
#else

#if !defined(RAZE_TARGET_INCLUDE) && !defined(RAZE_TARGET_BODY) && !defined(RAZE_ALGO_CORE_ALREADY_INCLUDED)
#  error "Define RAZE_TARGET_INCLUDE or RAZE_TARGET_BODY() before including ForEachTarget.h"
#endif

#include <src/raze/arch/TargetDispatchCore.h>

#define __RAZE_IN_FOREACH_PASS 1

#if !defined(__RAZE_CORE_TARGETS_BUILT__)
#define __RAZE_CORE_TARGETS_BUILT__ 1

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#include <raze/vx/Simd.h>
#include <raze/vx/DynamicSimd.h>
#include <raze/vx/Algorithm.h>
#include <raze/meta/EvalExpr.h>
#include <src/raze/arch/CoreAlgorithmIncludes.h>

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 1
#define __RAZE_CORE_PASS 1
#include <src/raze/arch/RunTargetPasses.h>
#undef  __RAZE_CORE_PASS

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_MT_SWAP3RANGES_EXPORTED)
#  define __RAZE_MT_SWAP3RANGES_EXPORTED 1
#  pragma push_macro("RAZE_ALGO_TPL")
#  pragma push_macro("RAZE_ALGO_HEADER")
#  undef  RAZE_ALGO_TPL
#  define RAZE_ALGO_TPL swap_3_ranges_t
#  define RAZE_ALGO_EXPORT_ONLY 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  undef  RAZE_ALGO_EXPORT_ONLY
#  pragma pop_macro("RAZE_ALGO_HEADER")
#  pragma pop_macro("RAZE_ALGO_TPL")
#endif

#endif // !defined(__RAZE_CORE_TARGETS_BUILT__)

#if !defined(RAZE_ALGO_CORE_ALREADY_INCLUDED)
#  undef  RAZE_ONCE
#  define RAZE_ONCE 0

#  undef  __RAZE_TARGET_ACTIVE
#  define __RAZE_TARGET_ACTIVE 1
#  include <src/raze/arch/RunTargetPasses.h>
#endif

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#undef  __RAZE_IN_FOREACH_PASS

#undef  RAZE_ONCE
#define RAZE_ONCE 1

#endif // defined(__RAZE_IN_FOREACH_PASS)