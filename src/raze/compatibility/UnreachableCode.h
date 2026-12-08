#pragma once 

#include <src/raze/compatibility/CompilerDetection.h>
#include <utility>

#if !defined(raze_unused)
#  define raze_unused(variable) ((void)(variable))
#endif // !defined(raze_unused)

#if !defined(raze_unreachable)
#  if defined(__cpp_lib_unreachable) && __cpp_lib_unreachable >= 202202L
#    define raze_unreachable() ::std::unreachable()
#  elif defined(raze_cpp_gnu) || defined(raze_cpp_clang)
#    define raze_unreachable() __builtin_unreachable()
#  elif defined(raze_cpp_msvc)
#    define raze_unreachable() (__assume(0))
#  else
#    define raze_unreachable() ((void)0)
#  endif
#endif // !defined(raze_unreachable)

