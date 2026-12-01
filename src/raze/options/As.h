#ifndef RAZE_GUARD_SRC_RAZE_OPTIONS_AS_H_
#define RAZE_GUARD_SRC_RAZE_OPTIONS_AS_H_
#include <src/raze/compatibility/Compatibility.h>


__RAZE_OPTIONS_NAMESPACE_BEGIN

template <class T>
struct as {
    using type = T;

    constexpr as() noexcept {}
    explicit constexpr as(const T&)  noexcept {}
};

template <>
struct as<void> {
    using type = void;
    constexpr as() noexcept {}
};

__RAZE_OPTIONS_NAMESPACE_END
#endif
