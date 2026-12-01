#if defined(RAZE_TARGET_NAMESPACE)
#  if   RAZE_CURRENT_PASS_ID == 10 && !defined(RAZE_P10_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#    define RAZE_P10_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 20 && !defined(RAZE_P20_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#    define RAZE_P20_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 30 && !defined(RAZE_P30_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#    define RAZE_P30_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 40 && !defined(RAZE_P40_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#    define RAZE_P40_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  elif RAZE_CURRENT_PASS_ID == 50 && !defined(RAZE_P50_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#    define RAZE_P50_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#    define __RAZE_HDR_ENTER__ 1
#  else
#    define __RAZE_HDR_ENTER__ 0
#  endif
#elif !defined(RAZE_GUARD_SRC_RAZE_OPTIONS_AGGREGATOR_H_)
#  define RAZE_GUARD_SRC_RAZE_OPTIONS_AGGREGATOR_H_ 1
#  define __RAZE_HDR_ENTER__ 1
#else
#  define __RAZE_HDR_ENTER__ 0
#endif

#if __RAZE_HDR_ENTER__
#undef __RAZE_HDR_ENTER__

#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

struct unknown_key { 
    using type = unknown_key; 
};

template <concepts::option ... Options> 
struct aggregator:
    Options...
{
    constexpr aggregator() noexcept
        requires (sizeof...(Options) == 0 || (concepts::stateless_option<Options> && ...))
        = default;

    constexpr aggregator(const Options& ... opts) noexcept
        requires (sizeof...(Options) > 0)
        : Options(opts)... 
    {}

    using Options::operator()...;

    template <concepts::keyword Keyword> 
    constexpr raze_always_inline auto operator()(const Keyword&) const noexcept {
        return unknown_key{};
    }
};


__RAZE_OPTIONS_NAMESPACE_END

#else
#  undef __RAZE_HDR_ENTER__
#endif
