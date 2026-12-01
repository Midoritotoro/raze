#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_DISPATCHCALL_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_DISPATCHCALL_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>
#include <src/raze/options/Fetch.h>
#include <src/raze/options/ConditionalCallable.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class F, class ... Args>
constexpr raze_no_stack_protector raze_always_inline decltype(auto) dispatch_call(const F& f, Args&& ... args)
    noexcept(noexcept(f.behavior(f.options(), std::forward<Args>(args)...)))
{
	return f.behavior(f.options(), std::forward<Args>(args)...);
}

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif

#include <raze/vx/Expr.h>
