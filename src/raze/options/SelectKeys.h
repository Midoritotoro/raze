#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_SELECTKEYS_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_SELECTKEYS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>
#include <src/raze/options/Settings.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class Key, concepts::keyword ... Keywords>
struct filter {
    using type = keys<Keywords...>;

    template <class T> 
    constexpr raze_always_inline auto operator+(const keys<T>&) const noexcept {
        using kw_t = typename T::keyword_type;

        if constexpr (!std::same_as<Key, typename kw_t::tag_type>) return filter<Key, Keywords..., kw_t>{};
        else return *this;
    }
};

template <class Key, class Select>
struct select_keys;

template <class Key, concepts::option ... Options>
struct select_keys<Key, settings<Options...>> :
    decltype((filter<typename Key::tag_type>{} + ... + keys<Options>{}))
{};

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
