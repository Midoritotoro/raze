// Intentionally has no include guard: included once per enabled ISA tier by RunTargetPasses.h.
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

#undef RAZE_TARGET_ATTR_STR
#undef RAZE_TARGET_RVV_B_OVERRIDE
#undef RAZE_TARGET_SVE2_OVERRIDE
#undef RAZE_TARGET_SVE_OVERRIDE
#undef RAZE_TARGET_FAST_BMI2_OVERRIDE
#undef RAZE_TARGET_BMI2_OVERRIDE
#undef RAZE_TARGET_BMI1_OVERRIDE
#undef RAZE_TARGET_ISA_OVERRIDE
#undef RAZE_TARGET_NAMESPACE

