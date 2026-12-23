#if defined(__RAZE_IN_FOREACH_PASS)
#else

#if !defined(RAZE_TARGET_INCLUDE) && !defined(RAZE_TARGET_BODY) && !defined(RAZE_ALGO_CORE_ALREADY_INCLUDED)
#  error "Define RAZE_TARGET_INCLUDE or RAZE_TARGET_BODY() before including ForEachTarget.h"
#endif

#include <src/raze/arch/TargetDispatchCore.h>
#include <src/raze/concurrency/ParallelFwd.h>

#undef __RAZE_LAST_RUN_AVX2FASTBMI2
#undef __RAZE_CHOOSE_AVX2FASTBMI2
#if __RAZE_RUN_AVX2FASTBMI2_ALWAYS || \
    (__RAZE_CAN_OPT_IN_AVX2FASTBMI2 && (defined(RAZE_ALGO_AVX2FASTBMI2) || defined(RAZE_ENABLE_AVX2FASTBMI2)))
#  define __RAZE_LAST_RUN_AVX2FASTBMI2 1
#  define __RAZE_CHOOSE_AVX2FASTBMI2(fn) &N_AVX2FASTBMI2::fn
#else
#  define __RAZE_LAST_RUN_AVX2FASTBMI2 0
#  define __RAZE_CHOOSE_AVX2FASTBMI2(fn) nullptr
#endif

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
#endif // !defined(__RAZE_CORE_TARGETS_BUILT__)

#if __RAZE_LAST_RUN_AVX2FASTBMI2 && !defined(__RAZE_CORE_BUILT_AVX2FASTBMI2__)
#  define __RAZE_CORE_BUILT_AVX2FASTBMI2__ 1
#  undef  __RAZE_TARGET_ACTIVE
#  define __RAZE_TARGET_ACTIVE 1
#  define __RAZE_CORE_PASS 1
#  define RAZE_TARGET_NAMESPACE          N_AVX2FASTBMI2
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::AVX2FASTBMI2
#  define RAZE_TARGET_BMI1_OVERRIDE      1
#  define RAZE_TARGET_BMI2_OVERRIDE      1
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 1
#  define RAZE_TARGET_ATTR_STR           "avx2,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#  undef  __RAZE_CORE_PASS
#  undef  __RAZE_TARGET_ACTIVE
#  define __RAZE_TARGET_ACTIVE 0
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_MT_SWAP3RANGES_EXPORTED)
#  define __RAZE_MT_SWAP3RANGES_EXPORTED 1
#  pragma push_macro("RAZE_ALGO_TPL")
#  pragma push_macro("RAZE_ALGO_HEADER")
#  pragma push_macro("RAZE_ALGO_AVX2FASTBMI2")
#  undef  RAZE_ALGO_TPL
#  undef  RAZE_ALGO_AVX2FASTBMI2
#  define RAZE_ALGO_TPL swap_3_ranges_t
#  define RAZE_ALGO_EXPORT_ONLY 1
#  include <src/raze/arch/AutoMultiTarget.h>
#  undef  RAZE_ALGO_EXPORT_ONLY
#  pragma pop_macro("RAZE_ALGO_AVX2FASTBMI2")
#  pragma pop_macro("RAZE_ALGO_HEADER")
#  pragma pop_macro("RAZE_ALGO_TPL")
#endif

#if RAZE_AUTO_MULTITARGET_ENABLED && !defined(__RAZE_MT_MEMORY_EXPORTED)
#  include <src/raze/arch/MemoryMultiTargetExport.h>
#endif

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