#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_OPTIONS_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_OPTIONS_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_OPTIONS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Option.h>
#include <src/raze/options/Settings.h>
#include <src/raze/options/Merge.h>
#include <src/raze/options/Drop.h>
#include <tuple>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::settings Settings = settings<>>
struct options: 
    Settings
{
    constexpr raze_always_inline options() noexcept:
        Settings{} 
    {}

    template <concepts::option ... Options>
    constexpr raze_always_inline explicit options(Options&& ... opts) noexcept:
        Settings(std::forward<Options>(opts)...) 
    {}

    template <class ... Options>
    constexpr raze_always_inline explicit options(const settings<Options...>& opts) noexcept :
        Settings(opts) 
    {}

    template <concepts::keyword Keyword>
    constexpr raze_always_inline auto drop(const Keyword& kw) const noexcept {
        auto dropped = drop(kw, *this);
        return options<decltype(dropped)>{dropped};
    }

    template <concepts::keyword Keyword0, concepts::keyword ... Keywords>
    constexpr raze_always_inline auto drop(const Keyword0& kw0,
        const Keywords& ... kws) const noexcept
    {
        auto dropped = drop(kw0, *this);
        return options<decltype(dropped)>{dropped}.drop(kws...);
    }

    template <concepts::keyword Keyword>
    constexpr raze_always_inline auto extract(const Keyword& kw) const noexcept {
        auto value = (*this)[kw];
        auto dropped = drop(kw, *this);

        return std::tuple{value, options<decltype(dropped)>{dropped}};
    }
};

template <concepts::option ... Options>
options(const Options& ... opts) ->
    options<settings<Options...>>;

template <class ... Options>
options(const settings<Options...>&) ->
    options<settings<Options...>>;

template <concepts::option ... Options>
constexpr raze_always_inline auto make_options(Options&& ... opts) noexcept {
    return options<settings<std::remove_cvref_t<Options>...>>(std::forward<Options>(opts)...);
}

template <concepts::settings S0, concepts::settings S1>
constexpr static raze_always_inline auto merge_prefer_first(
    const options<S0>& base, const options<S1>& new_options) noexcept
{
    if constexpr (S0::size() == 0) {
        return new_options;
    }
    else if constexpr (S1::size() == 0) {
        return base;
    }
    else {
        auto result_options = merge(new_options, base);
        return options<decltype(result_options)>{result_options};
    }
}

template <class T>
concept callable_options = concepts::settings<T>;

template <class T>
concept callable_option = concepts::option<T>;

template <auto Decorator> 
struct exact_option {
    constexpr raze_always_inline auto process(auto const& base, 
        concepts::exactly<Decorator> auto const& opts) const noexcept
    {
        return merge_prefer_first(base, make_options(opts));
    }

     constexpr raze_always_inline auto default_to(auto const& base) const {
         return base;
     }
};
 
__RAZE_OPTIONS_NAMESPACE_END
#else
#  undef __RAZE_HDR_ENTER__
#endif
