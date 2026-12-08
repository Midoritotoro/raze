#pragma once

#include <src/raze/compatibility/CompilerDetection.h>
#include <src/raze/compatibility/CxxVersionDetection.h>
#include <src/raze/compatibility/LanguageFeatures.h>

#if raze_has_cxx23 && defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L

#  if !defined(raze_static_operator)
#    define raze_static_operator static
#  endif

#  if !defined(raze_const_operator)
#    define raze_const_operator
#  endif

#  if !defined(raze_static_lambda)
#    define raze_static_lambda static
#  endif

#else

#  if !defined(raze_static_operator)
#    define raze_static_operator
#  endif

#  if !defined(raze_const_operator)
#    define raze_const_operator const
#  endif

#  if !defined(raze_static_lambda)
#    define raze_static_lambda
#  endif

#endif // defined(__cpp_static_call_operator) && __cpp_static_call_operator >= 202207L
