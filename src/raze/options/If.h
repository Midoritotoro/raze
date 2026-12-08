#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_IF_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_IF_H_
#include <src/raze/options/Or.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class Condition>
struct if_ {
    static constexpr bool has_alternative = false;
    using condition_type = Condition;
    using stored_condition_type = std::conditional_t<vx::is_vla_type_v<Condition>, const Condition&, Condition>;

    constexpr explicit if_(const Condition& condition) noexcept:
        _condition(condition)
    {}

    constexpr raze_always_inline const Condition& mask() const noexcept {
        return _condition;
    }

    stored_condition_type _condition;
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
