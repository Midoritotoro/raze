#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_TYPEOR_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_TYPEOR_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_TYPEOR_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_TYPEOR_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_TYPEOR_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_TYPEOR_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_TYPEOR_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::keyword T, class Value> 
struct type_or {
    raze_no_unique_address Value _value;

    template <concepts::option ... Options>
    constexpr raze_always_inline auto operator()(Options&&... opts) const
        noexcept(noexcept(fetch(*this, std::forward<Options>(opts)...)))
    {
        return fetch(*this, std::forward<Options>(opts)...); 
    }
};

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
