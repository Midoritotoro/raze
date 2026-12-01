#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_FUNCTOR_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_FUNCTOR_H_
#include <src/raze/options/Options.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <template <class> class F>
constexpr inline auto functor = F<options<>>{};

__RAZE_OPTIONS_NAMESPACE_END
#endif
