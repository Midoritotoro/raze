#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_CONCEPTS_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_CONCEPTS_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Keys.h>
#include <concepts>


__RAZE_OPTIONS_CONCEPTS_NAMESPACE_BEGIN

template <class Key>
concept keyword = requires(Key key) {
    typename Key::tag_type;
    { Key::template accept<int>() } -> std::same_as<bool>;
};

template <class Option>
concept option = requires(const Option& opt) {
    typename std::remove_cvref_t<Option>::keyword_type;
    typename std::remove_cvref_t<Option>::stored_value_type;
    requires std::same_as<
        std::remove_cvref_t<decltype(opt(typename std::remove_cvref_t<Option>::keyword_type{}))>,
        typename std::remove_cvref_t<Option>::stored_value_type>;
};

template <class Option>
concept stateless_option = option<Option> && std::default_initializable<Option> && (
    std::is_empty_v<Option> ||
    std::is_empty_v<typename std::remove_cvref_t<Option>::stored_value_type>
);

template <class Settings> 
concept settings = requires(const Settings&) {
    typename Settings::settings_type;
};

template <class Option, auto Keyword>
concept exactly = std::same_as<typename Option::keyword_type, 
    std::remove_cvref_t<decltype(Keyword)>>;

template <class Key, class T>
concept checks_for = requires(Key) {
    { Key::template check<T>() };
};

__RAZE_OPTIONS_CONCEPTS_NAMESPACE_END


#else
#  undef __RAZE_HDR_ENTER__
#endif
