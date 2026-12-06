// Intentionally has no include guard: included once per enabled ISA tier by RunTargetPasses.h.
#if defined(RAZE_TARGET_SVE_BITS_OVERRIDE)
#  undef  RAZE_SVE_VECTOR_BITS
#  define RAZE_SVE_VECTOR_BITS RAZE_TARGET_SVE_BITS_OVERRIDE
#  undef  RAZE_HAS_SVE_SUPPORT
#  define RAZE_HAS_SVE_SUPPORT (RAZE_SVE_VECTOR_BITS > 0)
#  undef  RAZE_HAS_SVE2_SUPPORT
#  if defined(RAZE_TARGET_SVE2_OVERRIDE)
#    define RAZE_HAS_SVE2_SUPPORT (RAZE_TARGET_SVE2_OVERRIDE && (RAZE_SVE_VECTOR_BITS > 0))
#  else
#    define RAZE_HAS_SVE2_SUPPORT 0
#  endif
#endif

#if defined(__RAZE_CORE_PASS)
#  include <src/raze/arch/ResetTargetGuards.h>
   __RAZE_PUSH_TARGET(RAZE_TARGET_ATTR_STR)
#  include <raze/vx/Simd.h>
#  include <raze/vx/DynamicSimd.h>
#  include <raze/vx/Algorithm.h>
#  include <raze/meta/EvalExpr.h>
#  include <src/raze/arch/CoreAlgorithmIncludes.h>
   __RAZE_POP_TARGET()
#else
   __RAZE_PUSH_TARGET(RAZE_TARGET_ATTR_STR)
#  if defined(RAZE_TARGET_INCLUDE)
#    include RAZE_TARGET_INCLUDE
#  else
     RAZE_TARGET_BODY()
#  endif
   __RAZE_POP_TARGET()
#endif

#if defined(RAZE_TARGET_SVE_BITS_OVERRIDE)
#  undef  RAZE_SVE_VECTOR_BITS
#  define RAZE_SVE_VECTOR_BITS __RAZE_STATIC_SVE_VECTOR_BITS
#  undef  RAZE_HAS_SVE_SUPPORT
#  define RAZE_HAS_SVE_SUPPORT __RAZE_STATIC_HAS_SVE_SUPPORT
#  undef  RAZE_HAS_SVE2_SUPPORT
#  define RAZE_HAS_SVE2_SUPPORT __RAZE_STATIC_HAS_SVE2_SUPPORT
#  undef  RAZE_TARGET_SVE_BITS_OVERRIDE
#endif
#if defined(RAZE_TARGET_SVE2_OVERRIDE)
#  undef RAZE_TARGET_SVE2_OVERRIDE
#endif
#undef RAZE_TARGET_ATTR_STR
#if defined(RAZE_TARGET_BMI2_OVERRIDE)
#  undef RAZE_TARGET_BMI2_OVERRIDE
#endif
#if defined(RAZE_TARGET_BMI1_OVERRIDE)
#  undef RAZE_TARGET_BMI1_OVERRIDE
#endif
#undef RAZE_TARGET_ISA_OVERRIDE
#undef RAZE_TARGET_NAMESPACE

