// Intentionally has no include guard: included by ForEachTarget.h for core and algorithm passes.
#if __RAZE_RUN_SSE2
#  define RAZE_TARGET_NAMESPACE      N_SSE2
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE2
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
#  define RAZE_TARGET_ATTR_STR       "sse2"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_SSE42
#  define RAZE_TARGET_NAMESPACE      N_SSE42
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::SSE42
#  define RAZE_TARGET_BMI1_OVERRIDE  0
#  define RAZE_TARGET_BMI2_OVERRIDE  0
#  define RAZE_TARGET_ATTR_STR       "sse4.2,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX2FMA3
#  define RAZE_TARGET_NAMESPACE      N_AVX2FMA3
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX2FMA3
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
#  define RAZE_TARGET_ATTR_STR       "avx2,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define RAZE_TARGET_NAMESPACE      N_AVX512VLBWDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VLBWDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
#  define RAZE_TARGET_ATTR_STR       "avx512f,avx512bw,avx512dq,avx512vl,avx512cd,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX512VBMI2VLDQ
#  define RAZE_TARGET_NAMESPACE      N_AVX512VBMI2VLDQ
#  define RAZE_TARGET_ISA_OVERRIDE   ::raze::arch::ISA::AVX512VBMI2VLDQ
#  define RAZE_TARGET_BMI1_OVERRIDE  1
#  define RAZE_TARGET_BMI2_OVERRIDE  1
#  define RAZE_TARGET_ATTR_STR       "avx512f,avx512bw,avx512dq,avx512vl,avx512cd,avx512vbmi,avx512vbmi2,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

