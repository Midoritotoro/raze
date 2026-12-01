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
#include <raze/vx/EvalExpr.h>
#include <src/raze/algorithm/UncheckedAlgorithms.h>
#include <src/raze/algorithm/RangesSize.h>
#  include <src/raze/algorithm/EqualTo.h>

#undef  __RAZE_TARGET_ACTIVE
#define __RAZE_TARGET_ACTIVE 1

#if __RAZE_RUN_SSE2
#  define RAZE_CURRENT_PASS_ID       10
#  define RAZE_TARGET_NAMESPACE      N_SSE2
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE2
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET("sse2")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/vx/EvalExpr.h>
#  include <src/raze/algorithm/UncheckedAlgorithms.h>
#  include <src/raze/algorithm/RangesSize.h>
#  include <src/raze/algorithm/EqualTo.h>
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
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET("sse4.2,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/vx/EvalExpr.h>
#  include <src/raze/algorithm/UncheckedAlgorithms.h>
#  include <src/raze/algorithm/EqualTo.h>
#  include <src/raze/algorithm/RangesSize.h>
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
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET("avx2,fma,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/vx/EvalExpr.h>
#  include <src/raze/algorithm/UncheckedAlgorithms.h>
#  include <src/raze/algorithm/RangesSize.h>
#  include <src/raze/algorithm/EqualTo.h>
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
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/vx/EvalExpr.h>
#  include <src/raze/algorithm/UncheckedAlgorithms.h>
#  include <src/raze/algorithm/RangesSize.h>
#  include <src/raze/algorithm/EqualTo.h>
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#if __RAZE_RUN_AVX512VBMI2VLDQ
#  define RAZE_CURRENT_PASS_ID       50
#  define RAZE_TARGET_NAMESPACE      N_AVX512VBMI2VLDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VBMI2VLDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,avx512vbmi,avx512vbmi2,bmi,bmi2,lzcnt,popcnt")
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/vx/EvalExpr.h>
#  include <src/raze/algorithm/UncheckedAlgorithms.h>
#  include <src/raze/algorithm/RangesSize.h>
#  include <src/raze/algorithm/EqualTo.h>
   __RAZE_POP_TARGET()
#  undef RAZE_TARGET_BMI2_OVERRIDE
#  undef RAZE_TARGET_BMI1_OVERRIDE
#  undef RAZE_TARGET_ISA_OVERRIDE
#  undef RAZE_TARGET_NAMESPACE
#  undef RAZE_CURRENT_PASS_ID
#endif

#endif // !defined(__RAZE_CORE_TARGETS_BUILT__)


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

#if __RAZE_RUN_AVX512VBMI2VLDQ
#  define RAZE_CURRENT_PASS_ID       50
#  define RAZE_TARGET_NAMESPACE      N_AVX512VBMI2VLDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VBMI2VLDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
   __RAZE_PUSH_TARGET("avx512f,avx512bw,avx512dq,avx512vl,avx512cd,avx512vbmi,avx512vbmi2,bmi,bmi2,lzcnt,popcnt")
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