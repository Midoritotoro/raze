#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_DECORATEDWITH_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_DECORATEDWITH_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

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
#else
#  undef __RAZE_HDR_ENTER__
#endif
