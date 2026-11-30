#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_FETCH_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_FETCH_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_FETCH_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>
#include <src/raze/options/TypeOr.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::keyword Keyword, concepts::option ... Options>
constexpr raze_always_inline auto fetch(const Keyword& kw,
    const Options& ... opts) noexcept(noexcept(settings(opts...)[kw]))
{
    return settings(opts...)[kw];
}
    
template <concepts::keyword Keyword, class Value, concepts::option ... Options>
constexpr raze_always_inline auto fetch(const type_or<Keyword, Value>& kw,
    const Options& ... opts) noexcept(noexcept(settings(opts...)[kw]))
{
    return settings(opts...)[kw];
}

template <class Key, concepts::settings Settings>
constexpr raze_always_inline decltype(auto) fetch(const Key& key,
    const Settings& s) noexcept(noexcept(s[key]))
{
    return s[key];
}

template <auto Keyword, class ... Sources> 
struct fetch_t_impl;

template <auto Keyword, concepts::option ... Options>
struct fetch_t_impl<Keyword, Options...>  {
    using type = std::remove_cvref_t<decltype(fetch(Keyword, std::declval<Options>()...))>;
};

template <auto Keyword, concepts::settings Settings>
struct fetch_t_impl<Keyword, Settings>  {
    using type = std::remove_cvref_t<decltype(fetch(Keyword, std::declval<Settings>()))>;
};

template <auto Keyword, class ... Sources>
using fetch_t = typename fetch_t_impl<Keyword, Sources...>::type;

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
