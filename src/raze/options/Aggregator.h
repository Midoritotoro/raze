#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_AGGREGATOR_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_AGGREGATOR_H_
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
#endif
