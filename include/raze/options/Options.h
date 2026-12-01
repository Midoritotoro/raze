// This part of the API was inspired by the EVE project.
// The implementation has been adapted for raze::vx.

#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P10_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P20_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P30_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P40_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P50_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_INCLUDE_RAZE_OPTIONS_OPTIONS_H_)
#  define RAZE_GUARD_INCLUDE_RAZE_OPTIONS_OPTIONS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Aggregator.h>
#include <src/raze/options/As.h>
#include <src/raze/options/Call.h>
#include <src/raze/options/Callable.h>
#include <src/raze/options/Concepts.h>
#include <src/raze/options/ConditionalCallable.h>
#include <src/raze/options/DecoratedWith.h>
#include <src/raze/options/Drop.h>
#include <src/raze/options/Fetch.h>
#include <src/raze/options/Foldable.h>
#include <src/raze/options/Functor.h>
#include <src/raze/options/IgnoreNone.h>
#include <src/raze/options/Keys.h>
#include <src/raze/options/Keywords.h>
#include <src/raze/options/Merge.h>
#include <src/raze/options/Option.h>
#include <src/raze/options/Options.h>
#include <src/raze/options/SelectKeys.h>
#include <src/raze/options/Settings.h>
#include <src/raze/options/DispatchCall.h>
#include <src/raze/options/TypeOr.h>
#include <src/raze/options/Traits.h>
#include <src/raze/options/Unroller.h>

#else
#  undef __RAZE_HDR_ENTER__
#endif
