#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_DECORATEDWITH_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_DECORATEDWITH_H_
#include <src/raze/options/Concepts.h>
#include <src/raze/options/Foldable.h>
#include <src/raze/options/Fetch.h>
#include <src/raze/options/IgnoreNone.h>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class OptionsValues, class ... Options>
struct decorated_with: 
    OptionsValues, Options...
{
    using Options::process...;

    constexpr decorated_with() noexcept {}
    constexpr decorated_with(const OptionsValues& values) noexcept:
        OptionsValues(values) 
    {}

    raze_nodiscard constexpr raze_always_inline auto operator[](auto const& opts) const noexcept
        requires(requires(const OptionsValues& values) { 
            this->process(values, opts);
        })
    {
        return this->process(this->options(), opts);
    }

    raze_nodiscard constexpr raze_always_inline const OptionsValues& options() const noexcept {
        return static_cast<const OptionsValues&>(*this);
    }
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
