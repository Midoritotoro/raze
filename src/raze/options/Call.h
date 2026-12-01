#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_CALL_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_CALL_H_
#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class F>
struct call {
    constexpr call(F f) noexcept(std::is_nothrow_move_constructible_v<F>) :
        _callable(std::move(f))
    {}

    constexpr raze_always_inline auto perform() const
        noexcept(std::is_nothrow_invocable_v<const F&>) 
    {
        return _callable();
    }

    raze_no_unique_address F _callable;
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
