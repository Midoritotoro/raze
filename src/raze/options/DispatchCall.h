#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_DISPATCHCALL_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_DISPATCHCALL_H_
#include <src/raze/options/Concepts.h>
#include <src/raze/options/Fetch.h>
#include <src/raze/options/ConditionalCallable.h>
#include <raze/meta/Expr.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class F, class ... Args>
constexpr raze_no_stack_protector raze_always_inline decltype(auto) dispatch_call(const F& f, Args&& ... args)
    noexcept(noexcept(f.behavior(f.options(), std::forward<Args>(args)...)))
{
	return f.behavior(f.options(), std::forward<Args>(args)...);
}

__RAZE_OPTIONS_NAMESPACE_END
#endif
