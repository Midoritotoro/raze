#if defined(__RAZE_IN_FOREACH_PASS)
#else

#if !defined(RAZE_TARGET_INCLUDE) && !defined(RAZE_TARGET_BODY)
#  error "RAZE_TARGET_INCLUDE must be defined as a string path (not __FILE__) before including ForEachTarget.h"
#endif

//#if !defined(__RAZE_FOREACH_TARGET_CORE_INCLUDED__)
//#define __RAZE_FOREACH_TARGET_CORE_INCLUDED__ 1
#include <src/raze/arch/TargetDispatchCore.h>
//#endif // !defined(__RAZE_FOREACH_TARGET_CORE_INCLUDED__)


#define __RAZE_IN_FOREACH_PASS 1

#undef  RAZE_ONCE
#define RAZE_ONCE 0

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 1

#if __RAZE_RUN_SSE2
#  define RAZE_CURRENT_PASS_ID       10
#  define RAZE_TARGET_NAMESPACE      N_SSE2
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE2
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
   __RAZE_PUSH_TARGET("sse2")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_SSE42
#  define RAZE_CURRENT_PASS_ID       20
#  define RAZE_TARGET_NAMESPACE      N_SSE42
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE42
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
   __RAZE_PUSH_TARGET("sse4.2,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_AVX2FMA3
#  define RAZE_CURRENT_PASS_ID       30
#  define RAZE_TARGET_NAMESPACE      N_AVX2FMA3
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX2FMA3
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
   __RAZE_PUSH_TARGET("avx2,fma,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define RAZE_CURRENT_PASS_ID       40
#  define RAZE_TARGET_NAMESPACE      N_AVX512VLBWDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VLBWDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
   __RAZE_PUSH_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
       RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 0
#undef  __RAZE_IN_FOREACH_PASS

#undef  RAZE_ONCE
#define RAZE_ONCE 1

#endif // defined(__RAZE_IN_FOREACH_PASS)