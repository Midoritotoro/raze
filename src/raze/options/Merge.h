#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_MERGE_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_MERGE_H_
#include <src/raze/options/Concepts.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <concepts::option ... Options>
struct settings;

template <concepts::option ... Keys1, concepts::option ... Keys2>
constexpr raze_always_inline auto merge(const settings<Keys1...>& opts, 
    const settings<Keys2...>& defaults) noexcept
{
    if constexpr (sizeof...(Keys2) == 0 && sizeof...(Keys1) <= 1) {
        return opts;
    }
    else if constexpr (sizeof...(Keys1) == 0 && sizeof...(Keys2) <= 1) {
        return defaults;
    }
    else {
        auto selector = [] <class Key, class Options> (
            const Key&, const Options& os, const auto& d) noexcept
        {
            constexpr Key key;
            if constexpr(Options::contains(key)) return (key = os[key]);
            else return (key = d[key]);
        };

        auto select = [&] <class ... Keys> (const keys<Keys...>&, const auto& os, const auto& ds) noexcept {
            return settings(selector(Keys{}, os, ds)...);
        };

        using unique_keys_t = typename uniques<
            keys<typename Keys1::keyword_type...>,
            keys<typename Keys2::keyword_type...>>::type;
        return select(typename canonical_keys<unique_keys_t>::type{}, opts, defaults);
    }
}

__RAZE_OPTIONS_NAMESPACE_END
#endif
