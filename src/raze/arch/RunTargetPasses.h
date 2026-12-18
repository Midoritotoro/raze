// Intentionally has no include guard: included by ForEachTarget.h for core and algorithm passes.
#if __RAZE_RUN_SSE2
#  define RAZE_TARGET_NAMESPACE          N_SSE2
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::SSE2
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  define RAZE_TARGET_ATTR_STR           "sse2"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_SSE42
#  define RAZE_TARGET_NAMESPACE          N_SSE42
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::SSE42
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  define RAZE_TARGET_ATTR_STR           "sse4.2,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX2FMA3
#  define RAZE_TARGET_NAMESPACE          N_AVX2FMA3
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::AVX2FMA3
#  define RAZE_TARGET_BMI1_OVERRIDE      1
#  define RAZE_TARGET_BMI2_OVERRIDE      1
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  define RAZE_TARGET_ATTR_STR           "avx2,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if !defined(__RAZE_CORE_PASS) && __RAZE_LAST_RUN_AVX2FASTBMI2
#  define RAZE_TARGET_NAMESPACE          N_AVX2FASTBMI2
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::AVX2FASTBMI2
#  define RAZE_TARGET_BMI1_OVERRIDE      1
#  define RAZE_TARGET_BMI2_OVERRIDE      1
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 1
#  define RAZE_TARGET_ATTR_STR           "avx2,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX512VLBWDQ
#  define RAZE_TARGET_NAMESPACE          N_AVX512VLBWDQ
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::AVX512VLBWDQ
#  define RAZE_TARGET_BMI1_OVERRIDE      1
#  define RAZE_TARGET_BMI2_OVERRIDE      1
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 1
#  define RAZE_TARGET_ATTR_STR           "avx512f,avx512bw,avx512dq,avx512vl,avx512cd,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_AVX512VBMI2VLDQ
#  define RAZE_TARGET_NAMESPACE          N_AVX512VBMI2VLDQ
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::AVX512VBMI2VLDQ
#  define RAZE_TARGET_BMI1_OVERRIDE      1
#  define RAZE_TARGET_BMI2_OVERRIDE      1
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 1
#  define RAZE_TARGET_ATTR_STR           "avx512f,avx512bw,avx512dq,avx512vl,avx512cd,avx512vbmi,avx512vbmi2,fma,bmi,bmi2,lzcnt,popcnt"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_VSX
#  define RAZE_TARGET_NAMESPACE          N_VSX
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::VSX
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "altivec,vsx"
#  else
#    define RAZE_TARGET_ATTR_STR         "cpu=power7"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_VSX_P8
#  define RAZE_TARGET_NAMESPACE          N_VSX_P8
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::VSX_P8
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "altivec,vsx,power8-vector"
#  else
#    define RAZE_TARGET_ATTR_STR         "cpu=power8"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_VSX_P9
#  define RAZE_TARGET_NAMESPACE          N_VSX_P9
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::VSX_P9
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "altivec,vsx,power8-vector,power9-vector,isa-v30-instructions"
#  else
#    define RAZE_TARGET_ATTR_STR         "cpu=power9"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_VSX_P10
#  define RAZE_TARGET_NAMESPACE          N_VSX_P10
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::VSX_P10
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "altivec,vsx,power8-vector,power9-vector,isa-v30-instructions,power10-vector,isa-v31-instructions"
#  else
#    define RAZE_TARGET_ATTR_STR         "cpu=power10"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_NEON
#  define RAZE_TARGET_NAMESPACE          N_NEON
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::NEON
#  define RAZE_TARGET_SVE_OVERRIDE       0
#  define RAZE_TARGET_SVE2_OVERRIDE      0
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "neon"
#  else
#    define RAZE_TARGET_ATTR_STR         "+simd"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_SVE
#  define RAZE_TARGET_NAMESPACE          N_SVE
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::SVE
#  define RAZE_TARGET_SVE_OVERRIDE       1
#  define RAZE_TARGET_SVE2_OVERRIDE      0
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "sve"
#  else
#    define RAZE_TARGET_ATTR_STR         "+sve"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_SVE2
#  define RAZE_TARGET_NAMESPACE          N_SVE2
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::SVE2
#  define RAZE_TARGET_SVE_OVERRIDE       1
#  define RAZE_TARGET_SVE2_OVERRIDE      1
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  if defined(raze_cpp_clang)
#    define RAZE_TARGET_ATTR_STR         "sve,sve2"
#  else
#    define RAZE_TARGET_ATTR_STR         "+sve2"
#  endif
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_RVV10
#  define RAZE_TARGET_NAMESPACE          N_RVV10
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::RVV10
#  define RAZE_TARGET_RVV_B_OVERRIDE     0
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  define RAZE_TARGET_ATTR_STR           "arch=+v"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

#if __RAZE_RUN_RVV10_B
#  define RAZE_TARGET_NAMESPACE          N_RVV10_B
#  define RAZE_TARGET_ISA_OVERRIDE       ::raze::arch::ISA::RVV10_B
#  define RAZE_TARGET_RVV_B_OVERRIDE     1
#  define RAZE_TARGET_BMI1_OVERRIDE      0
#  define RAZE_TARGET_BMI2_OVERRIDE      0
#  define RAZE_TARGET_FAST_BMI2_OVERRIDE 0
#  define RAZE_TARGET_ATTR_STR           "arch=+v,+zba,+zbb"
#  include <src/raze/arch/RunSingleTargetPass.h>
#endif

