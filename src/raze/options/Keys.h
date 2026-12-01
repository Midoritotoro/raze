#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_KEYS_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_KEYS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_KEYS_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_KEYS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_KEYS_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_KEYS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_KEYS_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_KEYS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_KEYS_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_KEYS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_KEYS_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_KEYS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/compatibility/Compatibility.h>
#include <type_traits>

__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class ... Keys> 
struct keys {};

template <class Key, class Keys> 
struct contains;

template <class ... Keys, class Key>
struct contains<Key, keys<Keys...>>: 
    std::bool_constant<(std::same_as<Key, Keys> || ...)>
{};

template <class Key, class Keys, bool> 
struct append_if_impl;

template <class ... Keys, class Key> 
struct append_if_impl<Key, keys<Keys...>, true> {
    using type = keys<Keys...>;
};

template <class ... Keys, class Key> 
struct append_if_impl<Key, keys<Keys...>, false> {
    using type = keys<Keys..., Key>;
};

template <class Key, class Keys> 
struct append_if;

template <class Key, class Keys> 
struct append_if: 
    append_if_impl<Key, Keys, contains<Key, Keys>::value>
{};

template <class Key1, class Key2> 
struct uniques;

template <class Keys1, class Key2, class ... Keys2>
struct uniques<Keys1, keys<Key2, Keys2...>>:
    uniques<typename append_if<Key2, Keys1>::type, keys<Keys2...>>
{};

template <class Keys1> 
struct uniques<Keys1, keys<>> {
    using type = Keys1; 
};

template <class Key1, class Key2> 
struct contain_all;

template <class ... Keys1, class ... Keys2>
struct contain_all<keys<Keys1...>, keys<Keys2...>>: 
    std::bool_constant<(contains<Keys2, keys<Keys1...>>::value && ...)>
{};

template <class Key1, class Key2>
struct is_equivalent: 
    std::bool_constant<contain_all<Key2, Key1>::value && contain_all<Key1, Key2>::value>
{};

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
