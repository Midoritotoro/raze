#if !defined(raze_cpp_msvc_only) && !defined(__RAZE_IN_FOREACH_PASS) && !defined(RAZE_NO_AUTO_MULTITARGET)
#  pragma push_macro("RAZE_TARGET_INCLUDE")
#  pragma push_macro("RAZE_TARGET_BODY")
#  undef  RAZE_TARGET_INCLUDE
#  undef  RAZE_TARGET_BODY
#  define RAZE_TARGET_INCLUDE RAZE_ALGO_HEADER
#  include <src/raze/arch/ForEachTarget.h>
#  pragma pop_macro("RAZE_TARGET_BODY")
#  pragma pop_macro("RAZE_TARGET_INCLUDE")
#endif
#undef RAZE_ALGO_HEADER