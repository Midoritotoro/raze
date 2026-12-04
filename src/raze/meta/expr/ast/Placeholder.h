#pragma once

#include <raze/Types.h>
#include <type_traits>

namespace raze::meta {

template <sizetype Id>
struct placeholder {
    static constexpr sizetype index = Id;
};

template <class T>
struct is_placeholder : std::false_type {};

template <sizetype Id>
struct is_placeholder<placeholder<Id>> : std::true_type {};

template <class T>
constexpr inline bool is_placeholder_v = is_placeholder<std::remove_cvref_t<T>>::value;

} // namespace raze::meta

