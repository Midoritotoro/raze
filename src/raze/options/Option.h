#if !defined(RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_)
#  define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 0
#endif

#if defined(RAZE_TARGET_NAMESPACE)
#  if RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ != RAZE_CURRENT_PASS_ID
#    undef  RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_
#    if   RAZE_CURRENT_PASS_ID == 10
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 10
#    elif RAZE_CURRENT_PASS_ID == 20
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 20
#    elif RAZE_CURRENT_PASS_ID == 30
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 30
#    elif RAZE_CURRENT_PASS_ID == 40
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 40
#    elif RAZE_CURRENT_PASS_ID == 50
#      define RAZE_PASS_SRC_RAZE_OPTIONS_OPTION_H_ 50
#    endif
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_OPTION_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_OPTION_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::keyword Keyword, class Value>
struct option {
    using stored_value_type = std::decay_t<Value>;
    using keyword_type = Keyword;

    constexpr raze_always_inline const stored_value_type& operator()(const keyword_type&) const noexcept {
        return _contents;
    }

    raze_no_unique_address stored_value_type _contents;
};

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
