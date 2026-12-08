#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_OR_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_OR_H_
#include <src/raze/options/Concepts.h>
#include <src/raze/vx/VlaTypes.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class Condition, class Value>
struct or_ {
    static constexpr bool has_alternative = true;

    using alternative_type = Value;
    using condition_type = Condition;

    using stored_condition_type = std::conditional_t<vx::is_vla_type_v<Condition>, const Condition&, Condition>;
    using stored_value_type     = std::conditional_t<vx::is_vla_type_v<Value>, const Value&, Value>;

    constexpr or_(const Condition& c, const Value& v) noexcept:
        _cond(c), _alternative(v)
    {}

    constexpr or_(const or_&) noexcept = default;
    constexpr or_(or_&&) noexcept = default;

    constexpr or_& operator=(const or_&) noexcept
        requires (!vx::is_vla_type_v<Condition> && !vx::is_vla_type_v<Value>) = default;
    constexpr or_& operator=(or_&&) noexcept
        requires (!vx::is_vla_type_v<Condition> && !vx::is_vla_type_v<Value>) = default;

    constexpr raze_always_inline const Value& alternative() const noexcept {
        return _alternative;
    }

    constexpr raze_always_inline const Condition& mask() const noexcept {
        return _cond;
    }

    stored_condition_type _cond;
    stored_value_type _alternative;
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
