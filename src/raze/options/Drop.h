#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_DROP_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_DROP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_DROP_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_DROP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_DROP_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_DROP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_DROP_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_DROP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_DROP_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_DROP_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_DROP_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_DROP_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/SelectKeys.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::keyword Keyword, concepts::option ... Options>
constexpr raze_always_inline auto drop(const Keyword&, 
    const settings<Options...>& s) noexcept
{
    using selected_keys_t = typename select_keys<Keyword, settings<Options...>>::type;
        
    return [&] <class ... Keys> (keys<Keys...>) {
        return settings { (Keys{} = s[Keys{}])...};
    }(selected_keys_t{});
}

__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
