#pragma once

#include <src/raze/compatibility/Warnings.h>

#if !defined(raze_disable_unrolling)
#  if defined(raze_cpp_msvc_only)
#    define raze_disable_unrolling // raze_do_pragma(loop(no_vector))
#  elif defined(raze_cpp_clang)
#    define raze_disable_unrolling \
       raze_do_pragma(clang loop unroll(disable)) \
       raze_do_pragma(clang loop vectorize(disable)) \
       raze_do_pragma(clang loop interleave(disable))
#  elif defined(raze_cpp_gnu)
#    if defined(__OPTIMIZE__) && (raze_cpp_gnu >= 1400)
#      define raze_disable_unrolling \
          raze_do_pragma(GCC unroll 1) \
          raze_do_pragma(GCC novector)
#    else
#      define raze_disable_unrolling
#    endif // defined(__OPTIMIZE__)
#  elif defined(raze_cpp_nvhpc)
#    define raze_disable_unrolling \
       raze_do_pragma(loop nounroll) \
       raze_do_pragma(loop novector)
#  else
#    define raze_disable_unrolling
#  endif // defined(raze_cpp_msvc_only)
#endif // !defined(raze_disable_unrolling)


#if !defined(raze_vectorize) 
#  if defined(raze_cpp_msvc_only)
#    define raze_vectorize raze_do_pragma(loop(ivdep))
#  elif defined(raze_cpp_clang)
#    define raze_vectorize raze_do_pragma(clang loop vectorize(assume_safety))
#  elif defined(raze_cpp_gnu)
#    if defined(__OPTIMIZE__) && (raze_cpp_gnu >= 1400)
#      define raze_vectorize raze_do_pragma(GCC ivdep)
#    else
#      define raze_vectorize
#    endif // defined(__OPTIMIZE__)
#  elif defined(raze_cpp_nvhpc)
#    define raze_vectorize raze_do_pragma(loop vector)
#  else
#    define raze_vectorize
#  endif
#endif // !defined(raze_vectorize)
