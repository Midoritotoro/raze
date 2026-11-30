#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OR_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_OR_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_OR_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class Condition, class Value>
struct or_ {
    static constexpr bool has_alternative = true;

    using alternative_type = Value;
    using condition_type = Condition;

    constexpr or_(const Condition& c, const Value& v) noexcept:
        _cond(c), _alternative(v)
    {}

    constexpr or_(const or_&) noexcept = default;
    constexpr or_(or_&&) noexcept = default;

    constexpr or_& operator=(const or_&) noexcept = default;
    constexpr or_& operator=(or_&&) noexcept = default;

    constexpr raze_always_inline const Value& alternative() const noexcept {
        return _alternative;
    }

    constexpr raze_always_inline const Condition& mask() const noexcept {
        return _cond;
    }

    Condition _cond;
    Value _alternative;
};

__RAZE_OPTIONS_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
