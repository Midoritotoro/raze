#if defined(__RAZE_IN_FOREACH_PASS)
#else

#if !defined(RAZE_TARGET_INCLUDE) && !defined(RAZE_TARGET_BODY)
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

#endif // !defined(__RAZE_CORE_TARGETS_BUILT__)

#undef  RAZE_ONCE
#define RAZE_ONCE 0

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 1
#include <src/raze/arch/RunTargetPasses.h>

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#undef  __RAZE_IN_FOREACH_PASS

#undef  RAZE_ONCE
#define RAZE_ONCE 1

#endif // defined(__RAZE_IN_FOREACH_PASS)